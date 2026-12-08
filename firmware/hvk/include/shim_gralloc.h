/*
 * 93
 * shim_gralloc.h — the Android gralloc shim: Plate II, stratum IV,
 * left side.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * DOCTRINE: the shim is the ONLY part of the stack that knows it
 *   is running under Android's graphics-buffer regime. It speaks
 *   the published gralloc contract — allocate a buffer of a given
 *   size/format/usage, hand out a shareable file descriptor, lock
 *   for CPU access, unlock, free — and it presents the core with
 *   the same shape the DRM shim presents, so the core cannot tell
 *   which platform it is on. That indistinguishability IS the
 *   cross-platform claim of Plate II, and it is testable.
 * MECHANISM: the seat's backing store is a memfd — an anonymous,
 *   shareable, mmap-able file — which is the portable stand-in
 *   for the dma-buf the real Android seat will wrap. The seat
 *   says so; it does not call a memfd a dma-buf.
 */

#ifndef HVK_SHIM_GRALLOC_H
#define HVK_SHIM_GRALLOC_H

#include <stdint.h>

/* Pixel formats, seat values aligned to the published Android
 * HAL_PIXEL_FORMAT_* numbering where the seat serves them. */
enum hvk_pixel_format {
    HVK_FORMAT_RGBA_8888 = 1,
    HVK_FORMAT_RGBX_8888 = 2,
    HVK_FORMAT_RGB_888   = 3,
    HVK_FORMAT_RGB_565   = 4
};

/* Usage bits, seat values after the published GRALLOC_USAGE_*
 * shape: software read/write, hardware render/composer. */
enum hvk_usage {
    HVK_USAGE_SW_READ_OFTEN  = 0x00000003,
    HVK_USAGE_SW_WRITE_OFTEN = 0x00000030,
    HVK_USAGE_HW_RENDER      = 0x00000200,
    HVK_USAGE_HW_COMPOSER    = 0x00000800
};

typedef struct hvk_buffer hvk_buffer;

/* Allocate. Returns NULL on failure (bad format, bad size, OS
 * refusal) — failure is a value, not a crash. */
hvk_buffer *hvk_gralloc_alloc(uint32_t width, uint32_t height,
                              uint32_t format, uint64_t usage);

/* The shareable descriptor — the handle the core passes around.
 * -1 if the buffer has none (never for a live buffer here). */
int hvk_gralloc_fd(const hvk_buffer *buf);

/* Row stride in bytes, and total size in bytes. */
uint32_t hvk_gralloc_stride(const hvk_buffer *buf);
uint64_t hvk_gralloc_size(const hvk_buffer *buf);

/* Lock a rectangle for CPU access; returns the mapped address of
 * the rectangle's first pixel, or NULL. Unlock before free. */
void *hvk_gralloc_lock(hvk_buffer *buf, uint32_t x, uint32_t y,
                       uint32_t w, uint32_t h);
int   hvk_gralloc_unlock(hvk_buffer *buf);

void hvk_gralloc_free(hvk_buffer *buf);

#endif /* HVK_SHIM_GRALLOC_H */

/* 93 — Live, Love, and let Love, Live. */
