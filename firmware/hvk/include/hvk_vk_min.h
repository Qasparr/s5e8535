/*
 * 93
 * hvk_vk_min.h — the seat's transcription of the published Vulkan
 * ICD (installable client driver) interface subset it implements.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * DOCTRINE: "correct" is the founder's operative word — the driver
 *   is written to the published interfaces of the hardware. The
 *   Vulkan API and its loader–ICD interface are published contracts
 *   (Khronos Group). This header transcribes ONLY the subset the
 *   seat implements, with the spec's own values, so the core builds
 *   identically with or without an SDK present. Handles, result
 *   codes and the ICD entry points below are the contract's shapes,
 *   not inventions; where the seat's behaviour is narrower than the
 *   contract, hvk_core.c says so at the function.
 * MECHANISM: dispatchable handles are pointers to structs whose
 *   first word is the loader's dispatch table pointer — the ABI the
 *   loader requires. Non-dispatchable handles are opaque 64-bit.
 */

#ifndef HVK_VK_MIN_H
#define HVK_VK_MIN_H

#include <stdint.h>
#include <stddef.h>

#define HVK_VK_API_VERSION_1_0 0x00400000u /* VK_API_VERSION_1_0 */
#define HVK_VK_API_VERSION_1_2 0x00402000u /* VK_API_VERSION_1_2 */
#define HVK_VK_MAKE_VERSION(maj, min, pat) \
    (((uint32_t)(maj) << 22) | ((uint32_t)(min) << 12) | (uint32_t)(pat))

typedef enum hvk_vk_result {
    HVK_VK_SUCCESS = 0,
    HVK_VK_NOT_READY = 1,
    HVK_VK_TIMEOUT = 2,
    HVK_VK_EVENT_SET = 3,
    HVK_VK_EVENT_RESET = 4,
    HVK_VK_INCOMPLETE = 5,
    HVK_VK_ERROR_OUT_OF_HOST_MEMORY = -1,
    HVK_VK_ERROR_OUT_OF_DEVICE_MEMORY = -2,
    HVK_VK_ERROR_INITIALIZATION_FAILED = -3,
    HVK_VK_ERROR_DEVICE_LOST = -4,
    HVK_VK_ERROR_MEMORY_MAP_FAILED = -5,
    HVK_VK_ERROR_LAYER_NOT_PRESENT = -6,
    HVK_VK_ERROR_EXTENSION_NOT_PRESENT = -7,
    HVK_VK_ERROR_FEATURE_NOT_PRESENT = -8,
    HVK_VK_ERROR_INCOMPATIBLE_DRIVER = -9,
    HVK_VK_ERROR_TOO_MANY_OBJECTS = -10,
    HVK_VK_ERROR_FORMAT_NOT_SUPPORTED = -11,
    HVK_VK_ERROR_FRAGMENTED_POOL = -12,
    HVK_VK_ERROR_UNKNOWN = -13
} hvk_vk_result;

/* Dispatchable handle bases: first member is the loader data. */
typedef struct hvk_vk_instance_t   *hvk_vk_instance;
typedef struct hvk_vk_physdev_t    *hvk_vk_physdev;
typedef struct hvk_vk_device_t     *hvk_vk_device;
typedef struct hvk_vk_queue_t      *hvk_vk_queue;
typedef struct hvk_vk_cmdpool_t    *hvk_vk_cmdpool;
typedef struct hvk_vk_cmdbuf_t     *hvk_vk_cmdbuf;

typedef void *(*hvk_pfn_vk_void_function)(void);

/* The two entry points every Vulkan ICD must export, per the
 * published loader–ICD interface. */
void           *hvk_vk_icdGetInstanceProcAddr(hvk_vk_instance instance,
                                              const char *pName);
hvk_vk_result   hvk_vk_icdNegotiateLoaderICDInterfaceVersion(
                    uint32_t *pSupportedVersion);

#endif /* HVK_VK_MIN_H */

/* 93 — Live, Love, and let Love, Live. */
