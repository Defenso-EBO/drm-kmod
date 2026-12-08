#include <sys/types.h>
#include <sys/bus.h>
#include <sys/reboot.h>

#include <dev/pci/pcivar.h>

#include <linux/cdev.h>
#undef cdev
#include <linux/fb.h>	/* linuxkpi_skip_ddb */

#include <drm/drm_device.h>
#include <drm/drm_file.h>
#include <drm/drm_ioctl.h>
#include <drm/drm_print.h>
#include <drm/drm_os_freebsd.h>

#include <vm/vm_phys.h>

MALLOC_DEFINE(DRM_MEM_DRIVER, "drm_driver", "DRM DRIVER Data Structures");

SYSCTL_NODE(_dev, OID_AUTO, drm, CTLFLAG_RW, 0, "DRM args (compat)");
SYSCTL_LONG(_dev_drm, OID_AUTO, __drm_debug, CTLFLAG_RWTUN, &__drm_debug, 0, "drm debug flags (compat)");
SYSCTL_NODE(_hw, OID_AUTO, dri, CTLFLAG_RW, 0, "DRI args");
SYSCTL_LONG(_hw_dri, OID_AUTO, __drm_debug, CTLFLAG_RWTUN, &__drm_debug, 0, "drm debug flags");
SYSCTL_INT(_dev_drm, OID_AUTO, skip_ddb, CTLFLAG_RWTUN, &linuxkpi_skip_ddb, 0, "go straight to dumping core (compat)");
SYSCTL_INT(_hw_dri, OID_AUTO, skip_ddb, CTLFLAG_RWTUN, &linuxkpi_skip_ddb, 0, "go straight to dumping core");
#if defined(DRM_DEBUG_LOG_ALL)
int drm_debug_persist = 1;
#else
int drm_debug_persist = 0;
#endif
SYSCTL_INT(_dev_drm, OID_AUTO, drm_debug_persist, CTLFLAG_RWTUN, &drm_debug_persist, 0, "keep drm debug flags post-load (compat)");
SYSCTL_INT(_hw_dri, OID_AUTO, drm_debug_persist, CTLFLAG_RWTUN, &drm_debug_persist, 0, "keep drm debug flags post-load");

static struct callout reset_debug_log_handle;

static void
clear_debug_func(void *arg __unused)
{
	__drm_debug = 0;
}

void
cancel_reset_debug_log(void)
{
	callout_stop(&reset_debug_log_handle);
}

static void
reset_debug_log(void)
{
	if (drm_debug_persist)
		return;

	if (!callout_pending(&reset_debug_log_handle))
		callout_reset(&reset_debug_log_handle, 10*hz, clear_debug_func, NULL);
}

static int
sysctl_pci_id(SYSCTL_HANDLER_ARGS)
{
	uint16_t vid = arg2 & 0xFFFF;
	uint16_t pid = (arg2 >> 16) & 0xFFFF;
	char buf[32];

	snprintf(buf, sizeof(buf), "%x:%x", vid, pid);
	return (sysctl_handle_string(oidp, buf, sizeof(buf), req));
}

int
register_fictitious_range(struct drm_device *ddev, vm_paddr_t base, size_t size)
{
	int ret;

	/*
	 * A fictitious range is device memory. Over RAM, on amd64
	 * (VM_PHYSSEG_DENSE), vm_phys_fictitious_reg_range() would
	 * reinitialise the vm_page structures of real pages. xe on Lunar Lake
	 * puts its fbdev in system memory and passes fix.smem_start = 0
	 * (xe/display/intel_fbdev_fb.c, Wa_22019338487_display) through the
	 * FreeBSD part of intel_fbdev.c. Nothing to register then.
	 */
	if (base == 0 || size == 0 ||
	    vm_phys_paddr_to_vm_page(base) != NULL ||
	    vm_phys_paddr_to_vm_page(base + size - 1) != NULL)
		return (-EINVAL);

	vt_freeze_main_vd(base, size);

	ret = vm_phys_fictitious_reg_range(base, base + size,
#ifdef VM_MEMATTR_WRITE_COMBINING
					   VM_MEMATTR_WRITE_COMBINING
#else
					   VM_MEMATTR_UNCACHEABLE
#endif
	    );
	MPASS(ret == 0);

	ddev->fictitious_range_registered = true;

	return (ret);
}

void
unregister_fictitious_range(struct drm_device *ddev, vm_paddr_t base, size_t size)
{
	if (ddev->fictitious_range_registered) {
		vm_phys_fictitious_unreg_range(base, base + size);
		vt_unfreeze_main_vd();
	}
}

/* Framebuffer related code */

/*
 * True if dev is the device of a linuxkpi PCI driver: its newbus device is a
 * child of a pci bus, or, for a DRM driver, a drmn child of vgapci.
 * Not linuxkpi's dev_is_pci(), which compares the device's own devclass with
 * "pci". A KUnit mock device (child of root_bus) is not PCI: to_pci_dev() on
 * it would read past a struct device that is not in a struct pci_dev.
 */
bool
drm_freebsd_dev_is_pci(struct device *dev)
{
	device_t parent;

	if (dev == NULL || dev->bsddev == NULL)
		return (false);
	parent = device_get_parent(dev->bsddev);
	if (parent == NULL)
		return (false);
	/* Any PCI driver of linuxkpi: attached to the PCI device itself. */
	if (device_get_devclass(parent) == devclass_find("pci"))
		return (true);
	/*
	 * A DRM driver (pdrv->isdrm): attached to drmn, a child of vgapci,
	 * itself a PCI device (linux_pci_attach_device()). Its struct device
	 * is still the one of a struct pci_dev.
	 */
	return (device_get_devclass(parent) == devclass_find("vgapci") &&
	    device_get_parent(parent) != NULL &&
	    device_get_devclass(device_get_parent(parent)) ==
	    devclass_find("pci"));
}

int
drm_dev_alias(struct device *ldev, struct drm_minor *minor, const char *minor_str)
{
	struct sysctl_oid_list *oid_list;
	struct linux_cdev *cdevp;
	struct sysctl_oid *node;
	device_t dev = ldev->parent->bsddev;
	char buf[32];
	u32 tmp;
	int error;

	MPASS(dev != NULL);
	snprintf(buf, sizeof(buf), "%d", minor->index);
	/* Removed with the minor: the parent device can outlive it. */
	node = SYSCTL_ADD_NODE(NULL, SYSCTL_STATIC_CHILDREN(_dev_drm), OID_AUTO, buf,
	    CTLFLAG_RD, NULL, "DRM properties");
	minor->bsd_sysctl = node;
	oid_list = SYSCTL_CHILDREN(node);
	/* Only a PCI parent has PCI ivars (not a KUnit mock device). */
	if (drm_freebsd_dev_is_pci(ldev->parent)) {
		tmp = pci_get_vendor(dev) + ((u32)pci_get_device(dev) << 16);
		SYSCTL_ADD_PROC(NULL, oid_list, OID_AUTO, "PCI_ID",
		    CTLTYPE_STRING | CTLFLAG_RD, NULL, tmp,
		    sysctl_pci_id, "A", "PCI vendor and device ID");
	}
	SYSCTL_ADD_INT(NULL, oid_list, OID_AUTO, "type",
	    CTLFLAG_RD, &minor->type, 0,
	    "DRM minor type (0=primary, 2=render)");

	/*
	 * FreeBSD won't automaticaly create the corresponding device
	 * node as linux must so we find the corresponding one created by
	 * register_chrdev in drm_drv.c and alias it.
	 */
	snprintf(buf, sizeof(buf), "dri/%s", minor_str);
	cdevp = linux_find_cdev("drm", DRM_MAJOR, minor->index);
	MPASS(cdevp != NULL);
	if (cdevp == NULL)
		return (-ENXIO);
	minor->bsd_device = cdevp->cdev;

	/*
	 * MAKEDEV_CHECKNAME: make_dev_alias() panics on an existing name.
	 * Keep the alias so drm_dev_alias_free() can destroy it. buf is a
	 * format ("dri/renderD%d"); the index is substituted here.
	 */
	error = make_dev_alias_p(MAKEDEV_CHECKNAME, &minor->bsd_alias,
	    cdevp->cdev, buf, minor->index);
	if (error != 0) {
		minor->bsd_alias = NULL;
		minor->bsd_device = NULL;
		return (-error);
	}

	reset_debug_log();
	return (0);
}

/*
 * Undo drm_dev_alias(): remove its sysctls and destroy its alias, if any.
 * Idempotent. Called from drm_minor_alloc_release() when the drm_device is
 * released.
 */
void
drm_dev_alias_free(struct drm_minor *minor)
{
	struct cdev *alias;

	if (minor == NULL)
		return;
	if (minor->bsd_sysctl != NULL) {
		sysctl_remove_oid(minor->bsd_sysctl, 1, 1);
		minor->bsd_sysctl = NULL;
	}
	alias = minor->bsd_alias;
	if (alias == NULL)
		return;
	minor->bsd_alias = NULL;
	destroy_dev(alias);
}

static int
drm_modevent(module_t mod, int type, void *data)
{
	switch (type) {
	case MOD_LOAD:
		TUNABLE_LONG_FETCH("drm.debug", &__drm_debug);
		callout_init(&reset_debug_log_handle, 1);
		break;
	case MOD_UNLOAD:
		callout_drain(&reset_debug_log_handle);
		break;
	}
	return (0);
}

static moduledata_t drm_mod = {
	"drmn",
	drm_modevent,
	0
};

DECLARE_MODULE(drmn, drm_mod, SI_SUB_DRIVERS, SI_ORDER_FIRST);
MODULE_VERSION(drmn, 2);
#ifdef CONFIG_AGP
MODULE_DEPEND(drmn, agp, 1, 1, 1);
#endif
MODULE_DEPEND(drmn, linuxkpi, 1, 1, 1);
MODULE_DEPEND(drmn, linuxkpi_video, 1, 1, 1);
MODULE_DEPEND(drmn, dmabuf, 1, 1, 1);
#ifdef CONFIG_DEBUG_FS
MODULE_DEPEND(drmn, lindebugfs, 1, 1, 1);
#endif
