/* SPDX-License-Identifier: MIT */
/*
 * Copyright © 2023 Intel Corporation
 */

#ifndef _XE_TILE_SYSFS_H_
#define _XE_TILE_SYSFS_H_

#include "xe_tile_sysfs_types.h"

/*
 * device_attributes of a plain kobject (kobject_create_and_add(): freq0,
 * gtidle, throttle, memory): kobj_sysfs_ops passes the kobject itself as
 * the "struct device *" of show() and store(). Linux relies on the kobject
 * being the first member of struct device, so that &dev->kobj is that
 * kobject; it is not in linuxkpi's struct device (parent, irqents...
 * come first): use the pointer as the kobject.
 */
#ifndef xe_sysfs_dev_kobj
#ifdef __FreeBSD__
#define xe_sysfs_dev_kobj(dev)	((struct kobject *)(dev))
#else
#define xe_sysfs_dev_kobj(dev)	(&(dev)->kobj)
#endif
#endif

int xe_tile_sysfs_init(struct xe_tile *tile);

static inline struct xe_tile *
kobj_to_tile(struct kobject *kobj)
{
	return container_of(kobj, struct kobj_tile, base)->tile;
}

#endif /* _XE_TILE_SYSFS_H_ */
