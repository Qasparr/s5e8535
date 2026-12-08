/*
 * 93
 * hvk_core.h — HVK, the House Vulkan Core: stratum III of Plate II.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * DOCTRINE: the PanVK pattern, as the plate draws it — ONE driver
 *   core on a common abstraction layer, so the platform underneath
 *   (Android gralloc, Linux DRM) stops mattering. The core speaks
 *   the published Vulkan contract upward and the house shim
 *   contract downward; it contains no vendor code and no borrowed
 *   driver code. It is written to be carried UP the road — portable
 *   across ARM boards by design, per the founder's premise that
 *   ARM64 boards share infrastructure and differ in signatures:
 *   the board-specific facts live in ONE descriptor (below), and
 *   changing boards changes the descriptor, not the core.
 * MECHANISM: this header exposes the descriptor the core serves.
 *   The Vulkan-facing dispatch lives in hvk_core.c behind the ICD
 *   entry points declared in hvk_vk_min.h.
 */

#ifndef HVK_CORE_H
#define HVK_CORE_H

#include <stdint.h>

#include "hvk_vk_min.h"

/* MECHANISM: the board descriptor — every fact about the target
 * GPU that the core is allowed to know, in one place.
 * DOCTRINE: values are the PUBLISHED contract of the Mali-G68
 *   family (Arm Valhall architecture): vendor ID 0x13B5 is Arm's
 *   PCI/Khronos vendor ID; the G68 is a Valhall GPU and the MP2
 *   configuration carries 2 shader cores. Anything the desk has
 *   not verified on hardware is a declared seat value, marked as
 *   such in hvk_core.c, never a measured claim (SIM vs REAL,
 *   Plate III). */
typedef struct hvk_physical_device_desc {
    char     device_name[64];
    uint32_t vendor_id;            /* 0x13B5 — Arm                 */
    uint32_t device_id;            /* seat value for G68           */
    uint32_t api_version;          /* contract level the core serves */
    uint32_t shader_core_count;    /* MP2 = 2                      */
    uint32_t queue_family_count;
    uint32_t memory_heap_count;
    uint64_t heap_size_bytes[2];   /* device-local; host-visible   */
} hvk_physical_device_desc;

/* The descriptor for the s5e8535 platform's GPU, the Mali-G68 MP2
 * of the Exynos 1330 — the hardware Plate II names at stratum V. */
const hvk_physical_device_desc *hvk_mali_g68mp2_desc(void);

/* MECHANISM: the seat's submit record. The published VkSubmitInfo
 * carries the same two facts the seat's validation law needs —
 * how many command buffers, and which — and the seat reads them
 * from its own record until the executor layer parses the full
 * contract struct. Printed as a seat shape, not a contract claim. */
struct hvk_submit {
    uint32_t        command_buffer_count;
    hvk_vk_cmdbuf  *command_buffers;
};

/* MECHANISM: queue family flags, values per the published Vulkan
 * spec (VK_QUEUE_*_BIT). */
enum hvk_queue_flag {
    HVK_QUEUE_GRAPHICS = 0x1,
    HVK_QUEUE_COMPUTE  = 0x2,
    HVK_QUEUE_TRANSFER = 0x4
};

#endif /* HVK_CORE_H */

/* 93 — Live, Love, and let Love, Live. */
