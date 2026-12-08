/* SPDX-License-Identifier: MIT */
/*
 * Copyright © 2022 Intel Corporation
 */

#ifndef _XE_GT_DEBUGFS_H_
#define _XE_GT_DEBUGFS_H_

struct seq_file;
struct xe_gt;

void xe_gt_debugfs_register(struct xe_gt *gt);
int xe_gt_debugfs_simple_show(struct seq_file *m, void *data);
#ifdef __FreeBSD__
struct dentry;
struct drm_info_list;
struct drm_minor;
void xe_gt_debugfs_create_files(struct xe_gt *gt,
				const struct drm_info_list *files, int count,
				struct dentry *root, struct drm_minor *minor);
#endif

#endif
