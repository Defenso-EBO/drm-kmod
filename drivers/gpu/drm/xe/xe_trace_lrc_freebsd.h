/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Engendré par outils/trace_freebsd.py depuis xe_trace_lrc.h : ne pas modifier.
 * Points de trace de Linux sans effet sous FreeBSD (pas de ftrace),
 * avec les prototypes exacts de Linux (modèle *_trace_freebsd.h).
 */

#ifndef XE_TRACE_LRC_FREEBSD_H_
#define XE_TRACE_LRC_FREEBSD_H_

#include <linux/types.h>
#include "xe_gt_types.h"
#include "xe_lrc.h"
#include "xe_lrc_types.h"

static inline void
trace_xe_lrc_update_timestamp(struct xe_lrc *lrc, uint32_t old)
{
}

#endif /* XE_TRACE_LRC_FREEBSD_H_ */
