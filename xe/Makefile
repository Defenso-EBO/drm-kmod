# $FreeBSD$
#
# drm/xe (Linux v6.14), after xe/Makefile of the pr/6.12 branch by
# lutzbichler (92024c0a07); differences in NOTES.md.
#
# Without hwmon (HWMON, integrated GPU) and SR-IOV PF (PCI_IOV). userptr
# (HMM_MIRROR) and OA are built; the GSC proxy and HECI GSC (MEI) are built
# with STUB-XE-FREEBSD stubs (no MEI driver on FreeBSD).

# Root of drm-kmod, from this file: the KUnit variant (kunit/xe/Makefile)
# includes it from another directory.
_DRMKMOD:=	${.PARSEDIR:tA:H}

# `kconfig.mk` defines variables used to conditionally add files to $(SRCS).
.include "${_DRMKMOD}/kconfig.mk"

# xe options (Kconfig and Kconfig.profile of Linux 6.12). They only concern
# xe, so they are set here rather than in kconfig.mk, read by every module.
#  - DRM_XE_DISPLAY: display support (i915 code), y by default.
#  - DRM_XE_FORCE_PROBE: empty string, the Linux default. Lunar Lake does not
#    require force probe (lnl_desc in xe_pci.c).
#  - DRM_XE_ENABLE_SCHEDTIMEOUT_LIMIT: y by default; bounds the per-queue
#    timeouts (xe_exec_queue.c). The other Kconfig.profile options have the
#    same default values in xe_hw_engine.h.
KCONFIG+=	DRM_XE_DISPLAY \
		DRM_XE_FORCE_PROBE='""' \
		DRM_XE_ENABLE_SCHEDTIMEOUT_LIMIT
# DEV_COREDUMP: snapshot of the GPU state on a hang (xe_devcoredump.c), read
# as <device>/devcoredump/data; needs dev_coredumpm_timeout() and
# dev_coredump_put() of linuxkpi (noyau/0036). Linux: y with the default
# configurations of the distributions.
KCONFIG+=	DEV_COREDUMP
# HMM_MIRROR: userptr (DRM_XE_VM_BIND_OP_MAP_USERPTR, xe_hmm.c); needs
# mmu_interval_notifier and hmm_range_fault() of linuxkpi (noyau/0039),
# which hold the pages and are only invalidated when the address space of
# the process goes away. Linux: DRM_XE selects HMM_MIRROR.
KCONFIG+=	HMM_MIRROR

SRCDIR=	${_DRMKMOD}/drivers/gpu/drm/xe
I915_SRCDIR= ${_DRMKMOD}/drivers/gpu/drm/i915

.PATH:	${SRCDIR} \
	${SRCDIR}/display \
	${SRCDIR}/display/ext \
	${I915_SRCDIR} \
	${I915_SRCDIR}/display \
	${I915_SRCDIR}/soc

KMOD=	xe

EXPORT_SYMS=	YES

# Generated files (Kbuild: $(obj)/generated/xe_wa_oob.[ch]). xe_gen_wa_oob is
# a host tool written for glibc: FreeBSD has no program_invocation_short_name,
# getprogname(3) stands in for it without changing the source. Everything is
# generated in the object directory, never in the sources.
XE_GENERATED=	generated/xe_wa_oob.c generated/xe_wa_oob.h

xe_gen_wa_oob: ${SRCDIR}/xe_gen_wa_oob.c
	${CC_HOST:U${CC}} -O1 -include stdlib.h \
	    '-Dprogram_invocation_short_name=getprogname()' \
	    -o ${.TARGET} ${SRCDIR}/xe_gen_wa_oob.c

${XE_GENERATED}: xe_gen_wa_oob ${SRCDIR}/xe_wa_oob.rules
	mkdir -p generated
	./xe_gen_wa_oob ${SRCDIR}/xe_wa_oob.rules ${XE_GENERATED}

beforedepend: ${XE_GENERATED}
CLEANFILES+=	xe_gen_wa_oob ${XE_GENERATED}
CLEANDIRS+=	generated

# Core driver (xe-y of the Linux 6.14 Kbuild Makefile, without xe_trace*.c:
# see xe_trace_freebsd.h).
SRCS=	xe_bb.c \
	xe_bo.c \
	xe_bo_evict.c \
	xe_devcoredump.c \
	xe_device.c \
	xe_device_sysfs.c \
	xe_dma_buf.c \
	xe_drm_client.c \
	xe_exec.c \
	xe_execlist.c \
	xe_exec_queue.c \
	xe_force_wake.c \
	xe_ggtt.c \
	xe_gpu_scheduler.c \
	xe_gsc.c \
	xe_gsc_debugfs.c \
	xe_gsc_proxy.c \
	xe_gsc_submit.c \
	xe_gt.c \
	xe_gt_ccs_mode.c \
	xe_gt_clock.c \
	xe_gt_freq.c \
	xe_gt_idle.c \
	xe_gt_mcr.c \
	xe_gt_pagefault.c \
	xe_gt_sysfs.c \
	xe_gt_throttle.c \
	xe_gt_tlb_invalidation.c \
	xe_gt_topology.c \
	xe_guc.c \
	xe_guc_ads.c \
	xe_guc_capture.c \
	xe_guc_ct.c \
	xe_guc_db_mgr.c \
	xe_guc_hwconfig.c \
	xe_guc_id_mgr.c \
	xe_guc_klv_helpers.c \
	xe_guc_log.c \
	xe_guc_pc.c \
	xe_guc_submit.c \
	xe_heci_gsc.c \
	xe_huc.c \
	xe_hw_engine.c \
	xe_hw_engine_class_sysfs.c \
	xe_hw_engine_group.c \
	xe_hw_fence.c \
	xe_irq.c \
	xe_lrc.c \
	xe_migrate.c \
	xe_mmio.c \
	xe_mocs.c \
	xe_module.c \
	xe_oa.c \
	xe_observation.c \
	xe_pat.c \
	xe_pci.c \
	xe_pcode.c \
	xe_pm.c \
	xe_preempt_fence.c \
	xe_pt.c \
	xe_pt_walk.c \
	xe_query.c \
	xe_range_fence.c \
	xe_reg_sr.c \
	xe_reg_whitelist.c \
	xe_rtp.c \
	xe_ring_ops.c \
	xe_sa.c \
	xe_sched_job.c \
	xe_step.c \
	xe_sync.c \
	xe_tile.c \
	xe_tile_sysfs.c \
	xe_ttm_sys_mgr.c \
	xe_ttm_stolen_mgr.c \
	xe_ttm_vram_mgr.c \
	xe_tuning.c \
	xe_uc.c \
	xe_uc_fw.c \
	xe_vm.c \
	xe_vram.c \
	xe_vram_freq.c \
	xe_vsec.c \
	xe_wait_user_fence.c \
	xe_wa.c \
	xe_wopcm.c

# SR-IOV VF part: always built by Linux.
SRCS+=	xe_gt_sriov_vf.c \
	xe_guc_relay.c \
	xe_memirq.c \
	xe_sriov.c \
	xe_sriov_vf.c

# userptr: xe_hmm.c needs HMM.
.if !empty(KCONFIG:MHMM_MIRROR)
SRCS+=	xe_hmm.c
.endif

.if !empty(KCONFIG:MHWMON)
SRCS+=	xe_hwmon.c
.endif

.if !empty(KCONFIG:MPCI_IOV)
SRCS+=	xe_gt_sriov_pf.c \
	xe_gt_sriov_pf_config.c \
	xe_gt_sriov_pf_control.c \
	xe_gt_sriov_pf_migration.c \
	xe_gt_sriov_pf_monitor.c \
	xe_gt_sriov_pf_policy.c \
	xe_gt_sriov_pf_service.c \
	xe_lmtt.c \
	xe_lmtt_2l.c \
	xe_lmtt_ml.c \
	xe_pci_sriov.c \
	xe_sriov_pf.c
.endif

# Display code specific to xe
SRCS+=	i915_irq.c \
	i915_utils.c \
	intel_bo.c \
	intel_fb_bo.c \
	intel_fbdev_fb.c \
	xe_display.c \
	xe_display_misc.c \
	xe_display_rps.c \
	xe_display_wa.c \
	xe_dsb_buffer.c \
	xe_fb_pin.c \
	xe_hdcp_gsc.c \
	xe_plane_initial.c \
	xe_tdf.c

# SoC code shared with i915
SRCS+=	intel_dram.c \
	intel_pch.c \
	intel_rom.c

# Display code shared with i915
SRCS+=	icl_dsi.c \
	intel_alpm.c \
	intel_atomic.c \
	intel_atomic_plane.c \
	intel_audio.c \
	intel_backlight.c \
	intel_bios.c \
	intel_bw.c \
	intel_cdclk.c \
	intel_color.c \
	intel_combo_phy.c \
	intel_connector.c \
	intel_crtc.c \
	intel_crtc_state_dump.c \
	intel_cursor.c \
	intel_cx0_phy.c \
	intel_ddi.c \
	intel_ddi_buf_trans.c \
	intel_display.c \
	intel_display_conversion.c \
	intel_display_device.c \
	intel_display_driver.c \
	intel_display_irq.c \
	intel_display_params.c \
	intel_display_power.c \
	intel_display_power_map.c \
	intel_display_power_well.c \
	intel_display_wa.c \
	intel_dkl_phy.c \
	intel_dmc.c \
	intel_dmc_wl.c \
	intel_dp.c \
	intel_dp_aux.c \
	intel_dp_aux_backlight.c \
	intel_dp_hdcp.c \
	intel_dp_link_training.c \
	intel_dp_mst.c \
	intel_dp_test.c \
	intel_dpll.c \
	intel_dpll_mgr.c \
	intel_dpt_common.c \
	intel_drrs.c \
	intel_dsb.c \
	intel_dsi.c \
	intel_dsi_dcs_backlight.c \
	intel_dsi_vbt.c \
	intel_encoder.c \
	intel_fb.c \
	intel_fbc.c \
	intel_fdi.c \
	intel_fifo_underrun.c \
	intel_frontbuffer.c \
	intel_global_state.c \
	intel_gmbus.c \
	intel_hdcp.c \
	intel_hdcp_gsc_message.c \
	intel_hdmi.c \
	intel_hotplug.c \
	intel_hotplug_irq.c \
	intel_hti.c \
	intel_link_bw.c \
	intel_lspcon.c \
	intel_modeset_lock.c \
	intel_modeset_setup.c \
	intel_modeset_verify.c \
	intel_panel.c \
	intel_pfit.c \
	intel_pmdemand.c \
	intel_pps.c \
	intel_psr.c \
	intel_qp_tables.c \
	intel_quirks.c \
	intel_snps_phy.c \
	intel_tc.c \
	intel_vblank.c \
	intel_vdsc.c \
	intel_vga.c \
	intel_vrr.c \
	intel_wm.c \
	skl_scaler.c \
	skl_universal_plane.c \
	skl_watermark.c

# FreeBSD addition shared with i915 (also built by pr/6.12).
SRCS+=	intel_freebsd.c

.if !empty(KCONFIG:MACPI)
SRCS+=	intel_acpi.c \
	intel_opregion.c
.endif

.if !empty(KCONFIG:MDRM_FBDEV_EMULATION)
SRCS+=	intel_fbdev.c
.endif

.if !empty(KCONFIG:MDEBUG_FS)
SRCS+=	xe_debugfs.c \
	xe_gt_debugfs.c \
	xe_gt_sriov_vf_debugfs.c \
	xe_gt_stats.c \
	xe_guc_debugfs.c \
	xe_huc_debugfs.c \
	xe_uc_debugfs.c \
	intel_display_debugfs.c \
	intel_display_debugfs_params.c \
	intel_pipe_crc.c
.if !empty(KCONFIG:MPCI_IOV)
SRCS+=	xe_gt_sriov_pf_debugfs.c
.endif
.endif

SRCS	+=			\
	${LINUXKPI_GENSRCS}	\
	opt_acpi.h		\
	opt_drm.h		\
	opt_syscons.h		\
	acpi_if.h		\
	bus_if.h		\
	fb_if.h			\
	device_if.h		\
	pci_if.h		\
	pci_iov_if.h		\
	vnode_if.h

CLEANFILES+= ${KMOD}.ko.full ${KMOD}.ko.debug

.include <bsd.kmod.mk>

# Any object may include <generated/xe_wa_oob.h>: generate it before
# compiling, even without make depend. OBJS is only set by bsd.kmod.mk.
${OBJS}: ${XE_GENERATED}

# These Makefiles are included after <bsd.kmod.mk> because they expand
# variables defined by it.
.include "${_DRMKMOD}/linuxkpi_version.mk"
.include "${_DRMKMOD}/compiler_flags.mk"

CFLAGS+= -I${_DRMKMOD}/linuxkpi/bsd/include
CFLAGS+= -I${SYSDIR}/compat/linuxkpi/common/include
CFLAGS+= -I${SYSDIR}/compat/linuxkpi/dummy/include

CFLAGS+= -I${_DRMKMOD}/include
CFLAGS+= -I${_DRMKMOD}/include/drm
CFLAGS+= -I${_DRMKMOD}/include/uapi
CFLAGS+= -I${SRCDIR:H:H}
# Kbuild: -I$(obj) -I$(src); $(obj) holds generated/.
CFLAGS+= -I${.OBJDIR}
CFLAGS+= -I${SRCDIR}
# Kbuild, with CONFIG_DRM_XE_DISPLAY
CFLAGS+= -I${SRCDIR}/display/ext
CFLAGS+= -I${SRCDIR}/compat-i915-headers
CFLAGS+= -I${I915_SRCDIR}/display
CFLAGS+= -Ddrm_i915_private=xe_device

CFLAGS+= '-DKBUILD_MODNAME="${KMOD}"'
CFLAGS+= '-DLINUXKPI_PARAM_PREFIX=xe_' -DDRM_SYSCTL_PARAM_PREFIX=_${KMOD}
CFLAGS+= ${KCONFIG:C/(.*)/-DCONFIG_\1/}
CFLAGS+= -DXE

# Re-instate -Wno-cast-qual for all files, as i915/Makefile does: test_bit()
# and friends cast const pointers to volatile ones. The other two follow the
# drm-kmod convention for the shared i915 code.
CWARNFLAGS += -Wno-pointer-arith -Wno-cast-qual -Wno-format

# Per-file flags: only for warnings shown to be false positives (NOTES.md).
#
# -Winitializer-overrides: designated initialisers deliberately override a
# field set by a macro (platform descriptors, workaround tables). Linux
# builds without it (scripts/Makefile.extrawarn, -Wno-override-init, an
# alias of this warning for clang, outside W=1).
CWARNFLAGS.xe_pci.c=			-Wno-initializer-overrides
CWARNFLAGS.xe_wa.c=			-Wno-initializer-overrides
CWARNFLAGS.intel_display_device.c=	-Wno-initializer-overrides
CWARNFLAGS.intel_fbdev.c=		-Wno-initializer-overrides
