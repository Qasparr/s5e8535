/*
 * 93
 * shim_gralloc.c — the gralloc shim's mechanism (see the header
 * for the doctrine). memfd-backed, portable across any Linux —
 * which is the point of a shim seat: it runs in the chamber today
 * and under Android's regime by rebacking, not by rewriting.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Anno V:xii e.n. — Method of Science, Aim of Religion.
 */

#define _GNU_SOURCE
#include "shim_gralloc.h"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syscall.h>

struct hvk_buffer {
    int      fd;
    uint32_t width, height, format;
    uint64_t usage;
    uint32_t stride;     /* bytes per row            */
    uint64_t size;       /* stride * height          */
    void    *map;        /* non-NULL while locked    */
};

static uint32_t hvk_bytes_per_pixel(uint32_t format)
{
    switch (format) {
    case HVK_FORMAT_RGBA_8888: return 4;
    case HVK_FORMAT_RGBX_8888: return 4;
    case HVK_FORMAT_RGB_888:   return 3;
    case HVK_FORMAT_RGB_565:   return 2;
    default:                   return 0;
    }
}

hvk_buffer *hvk_gralloc_alloc(uint32_t width, uint32_t height,
                              uint32_t format, uint64_t usage)
{
    hvk_buffer *b;
    uint32_t bpp = hvk_bytes_per_pixel(format);
    int fd;

    if (bpp == 0 || width == 0 || height == 0)
        return NULL;

    b = (hvk_buffer *)calloc(1, sizeof *b);
    if (!b)
        return NULL;

    /* MECHANISM: rows padded to 16 bytes — the alignment the
     * gralloc contract habitually guarantees, kept here so code
     * written against the seat sees the real shape. */
    b->stride = ((width * bpp) + 15u) & ~15u;
    b->size = (uint64_t)b->stride * height;
    b->width = width;
    b->height = height;
    b->format = format;
    b->usage = usage;

    fd = (int)syscall(SYS_memfd_create, "hvk-gralloc-seat", 0);
    if (fd < 0 || ftruncate(fd, (off_t)b->size) != 0) {
        if (fd >= 0)
            close(fd);
        free(b);
        return NULL;
    }
    b->fd = fd;
    return b;
}

int hvk_gralloc_fd(const hvk_buffer *buf)
{
    return buf ? buf->fd : -1;
}

uint32_t hvk_gralloc_stride(const hvk_buffer *buf)
{
    return buf ? buf->stride : 0;
}

uint64_t hvk_gralloc_size(const hvk_buffer *buf)
{
    return buf ? buf->size : 0;
}

void *hvk_gralloc_lock(hvk_buffer *buf, uint32_t x, uint32_t y,
                       uint32_t w, uint32_t h)
{
    uint32_t bpp;
    if (!buf || buf->map)
        return NULL;
    if (x + w > buf->width || y + h > buf->height)
        return NULL;
    buf->map = mmap(NULL, (size_t)buf->size, PROT_READ | PROT_WRITE,
                    MAP_SHARED, buf->fd, 0);
    if (buf->map == MAP_FAILED) {
        buf->map = NULL;
        return NULL;
    }
    bpp = hvk_bytes_per_pixel(buf->format);
    return (uint8_t *)buf->map + (size_t)y * buf->stride +
           (size_t)x * bpp;
}

int hvk_gralloc_unlock(hvk_buffer *buf)
{
    if (!buf || !buf->map)
        return -1;
    munmap(buf->map, (size_t)buf->size);
    buf->map = NULL;
    return 0;
}

void hvk_gralloc_free(hvk_buffer *buf)
{
    if (!buf)
        return;
    if (buf->map)
        hvk_gralloc_unlock(buf);
    close(buf->fd);
    free(buf);
}

/* 93 — Live, Love, and let Love, Live. */
