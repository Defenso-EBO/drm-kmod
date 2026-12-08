/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Engendré par outils/trace_freebsd.py depuis xe_trace_guc.h : ne pas modifier.
 * Points de trace de Linux sans effet sous FreeBSD (pas de ftrace),
 * avec les prototypes exacts de Linux (modèle *_trace_freebsd.h).
 */

#ifndef XE_TRACE_GUC_FREEBSD_H_
#define XE_TRACE_GUC_FREEBSD_H_

#include <linux/types.h>
#include "xe_device_types.h"
#include "xe_guc_exec_queue_types.h"

static inline void
trace_xe_guc_ct_h2g_flow_control(struct xe_device *xe, u32 _head, u32 _tail, u32 size, u32 space, u32 len)
{
}

static inline void
trace_xe_guc_ct_g2h_flow_control(struct xe_device *xe, u32 _head, u32 _tail, u32 size, u32 space, u32 len)
{
}

static inline void
trace_xe_guc_ctb_h2g(struct xe_device *xe, u8 gt_id, u32 action, u32 len, u32 _head, u32 tail)
{
}

static inline void
trace_xe_guc_ctb_g2h(struct xe_device *xe, u8 gt_id, u32 action, u32 len, u32 _head, u32 tail)
{
}

#endif /* XE_TRACE_GUC_FREEBSD_H_ */
