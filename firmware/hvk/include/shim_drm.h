/*
 * 93
 * shim_drm.h — the Linux DRM shim: Plate II, stratum IV, right
 * side.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * DOCTRINE: the mirror of the gralloc shim. Where Android's side
 *   wraps buffer handles, the Linux side opens DRM device nodes
 *   (/dev/dri/cardN, renderD128) and speaks the kernel's published
 *   DRM ioctl contract. The core above cannot tell which shim it
 *   sits on — that is the cross-platform claim, again.
 * MECHANISM: this strike's shim PROBES. It opens a node and reads
 *   the driver identity with DRM_IOCTL_VERSION — the first
 *   question any DRM client asks — and reports what it found,
 *   including the honest answer "no device" when the chamber has
 *   none to give. Buffer creation over DRM (dumb buffers / GEM)
 *   is the next layer; the probe is the seat.
 */

#ifndef HVK_SHIM_DRM_H
#define HVK_SHIM_DRM_H

#include <stdint.h>

typedef struct hvk_drm_probe {
    int      present;        /* 1 if a DRM device answered        */
    char     name[64];       /* driver name, e.g. "virtio_gpu"     */
    uint32_t version_major;
    uint32_t version_minor;
    uint32_t version_patchlevel;
} hvk_drm_probe;

/* Probe one node (e.g. "/dev/dri/card0"). Returns 0 when the node
 * was opened and answered (probe->present says whether it is a
 * DRM device), -1 when the node could not be opened at all. */
int hvk_drm_probe_node(const char *path, hvk_drm_probe *out);

#endif /* HVK_SHIM_DRM_H */

/* 93 — Live, Love, and let Love, Live. */
