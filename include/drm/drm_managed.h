/* Public domain. */

#ifndef _DRM_MANAGED_H_
#define _DRM_MANAGED_H_

#include <linux/types.h>
#include <linux/gfp.h>
#include <linux/mutex.h>
#include <linux/overflow.h>

struct drm_device;

typedef void (*drmm_func_t)(struct drm_device *, void *);

void *drmm_kzalloc(struct drm_device *, size_t, int);
void *drmm_kcalloc(struct drm_device *, size_t, size_t, int);
char *drmm_kstrdup(struct drm_device *, const char *, int);
void drmm_kfree(struct drm_device *, void *);
int drmm_add_action(struct drm_device *, drmm_func_t, void *);
int drmm_add_action_or_reset(struct drm_device *, drmm_func_t, void *);

/* Linux v6.14 API, used by drm/xe. */
void *drmm_kmalloc(struct drm_device *, size_t, gfp_t);
void drmm_release_action(struct drm_device *, drmm_func_t, void *);
void __drmm_mutex_release(struct drm_device *, void *);

static inline void *
drmm_kmalloc_array(struct drm_device *dev, size_t n, size_t size, gfp_t flags)
{
	size_t bytes;

	if (unlikely(check_mul_overflow(n, size, &bytes)))
		return (NULL);
	return (drmm_kmalloc(dev, bytes, flags));
}

/* mutex_init(), with mutex_destroy() when the drm_device is released. */
#define	drmm_mutex_init(dev, lock) ({					\
	mutex_init(lock);						\
	drmm_add_action_or_reset(dev, __drmm_mutex_release, lock);	\
})

#endif
