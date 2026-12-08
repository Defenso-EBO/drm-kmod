/* SPDX-License-Identifier: MIT */
/*
 * Copyright © 2023 Intel Corporation
 */

#ifndef _XE_MODULE_H_
#define _XE_MODULE_H_

#include <linux/types.h>

struct work_struct;

/* Module modprobe variables */
struct xe_modparam {
	bool force_execlist;
	bool probe_display;
	u32 force_vram_bar_size;
	int guc_log_level;
	char *guc_firmware_path;
	char *huc_firmware_path;
	char *gsc_firmware_path;
	char *force_probe;
#ifdef CONFIG_PCI_IOV
	unsigned int max_vfs;
#endif
	int wedged_mode;
};

extern struct xe_modparam xe_modparam;

/* Backport of Linux 9b7e60184f4b (v7.2-rc4): see xe_module.c */
bool xe_destroy_wq_queue(struct work_struct *work);
void xe_destroy_wq_flush(void);

#endif

