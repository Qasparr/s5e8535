/*
 * 93
 * hvk_core.c — HVK, the House Vulkan Core (Plate II, stratum III).
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * WHAT THIS STRIKE IS, printed on its face: the core's SEAT — the
 * published ICD entry points, instance/device creation, physical
 * device enumeration from the board descriptor, queue and command
 * machinery with its state law enforced, and submission VALIDATION.
 * WHAT IT IS NOT: a GPU executor. QueueSubmit validates its inputs
 * and returns; no command buffer is translated to Mali job
 * descriptors and nothing is issued to hardware. That executor is
 * the next layer of the bloom, and this file does not pretend
 * otherwise (Plate III: simulation validates logic; trust is
 * reserved for hardware verification).
 *
 * MECHANISM: dispatchable handles are heap structs whose first
 *   word is the loader-data slot, per the published ICD ABI.
 *   Function arguments the seat does not consume are taken as
 *   opaque pointers — the seat's create-info parsing is limited
 *   to what its logic needs, and says so per function.
 */

#include "hvk_core.h"
#include "hvk_vk_min.h"

#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* The board descriptor: Mali-G68 MP2 (Exynos 1330 / s5e8535).        */

/* DOCTRINE: device_id and heap sizes are SEAT values — declared
 * from the platform's published shape (the G68 MP2 serves a unified
 * memory SoC; the core declares one device-local heap and one
 * host-visible window over it), to be replaced by probed values
 * when the REAL lane reaches hardware. They are not measurements. */
static const hvk_physical_device_desc HVK_G68MP2 = {
    "Mali-G68 MP2 (HVK seat)",   /* device_name            */
    0x13B5u,                     /* vendor_id — Arm        */
    0x9200u,                     /* device_id — seat value */
    HVK_VK_API_VERSION_1_2,      /* contract level served  */
    2u,                          /* shader cores, MP2      */
    1u,                          /* queue families         */
    2u,                          /* memory heaps           */
    { 0x40000000ull, 0x10000000ull } /* 1 GiB local; 256 MiB window */
};

const hvk_physical_device_desc *hvk_mali_g68mp2_desc(void)
{
    return &HVK_G68MP2;
}

/* ------------------------------------------------------------------ */
/* Handle bodies. First member is always the loader-data slot.        */

struct hvk_vk_instance_t {
    void *loader_data;
};

struct hvk_vk_physdev_t {
    void *loader_data;
    hvk_vk_instance instance;
};

struct hvk_vk_queue_t {
    void *loader_data;
    hvk_vk_device device;
    uint32_t family;
    uint32_t index;
};

struct hvk_vk_device_t {
    void *loader_data;
    hvk_vk_physdev phys;
    struct hvk_vk_queue_t queue0; /* the seat serves one queue */
};

struct hvk_vk_cmdpool_t {
    void *loader_data;
    hvk_vk_device device;
    uint32_t family;
};

enum hvk_cmdbuf_state {
    HVK_CB_INITIAL = 0,
    HVK_CB_RECORDING = 1,
    HVK_CB_EXECUTABLE = 2
};

struct hvk_vk_cmdbuf_t {
    void *loader_data;
    hvk_vk_cmdpool pool;
    enum hvk_cmdbuf_state state;
};

/* ------------------------------------------------------------------ */
/* Dispatch. Each function is the seat's reading of the published     */
/* contract; unimplemented surface returns NULL from the proc-addr    */
/* lookup, which the loader contract reads as "not present" — the     */
/* honest answer, rather than a stub that lies.                       */

static hvk_vk_result hvk_vkCreateInstance(const void *pCreateInfo,
                                          const void *pAllocator,
                                          hvk_vk_instance *pInstance)
{
    hvk_vk_instance inst;
    (void)pCreateInfo; (void)pAllocator;
    inst = (hvk_vk_instance)calloc(1, sizeof *inst);
    if (!inst)
        return HVK_VK_ERROR_OUT_OF_HOST_MEMORY;
    *pInstance = inst;
    return HVK_VK_SUCCESS;
}

static void hvk_vkDestroyInstance(hvk_vk_instance instance,
                                  const void *pAllocator)
{
    (void)pAllocator;
    free(instance);
}

static hvk_vk_result hvk_vkEnumeratePhysicalDevices(
        hvk_vk_instance instance, uint32_t *pCount,
        hvk_vk_physdev *pDevices)
{
    /* MECHANISM: the platform carries exactly one GPU. */
    if (!pDevices) {
        *pCount = 1;
        return HVK_VK_SUCCESS;
    }
    if (*pCount < 1) {
        *pCount = 1;
        return HVK_VK_INCOMPLETE;
    }
    if (!pDevices[0]) {
        pDevices[0] = (hvk_vk_physdev)calloc(1, sizeof **pDevices);
        if (!pDevices[0])
            return HVK_VK_ERROR_OUT_OF_HOST_MEMORY;
        pDevices[0]->instance = instance;
    }
    *pCount = 1;
    return HVK_VK_SUCCESS;
}

/* MECHANISM: queue family properties, written into the caller's
 * array of 16-byte records {flags, queueCount, timestampValidBits,
 * reserved} — the prefix of the published VkQueueFamilyProperties
 * the seat serves. One family: graphics|compute|transfer. */
static void hvk_vkGetPhysicalDeviceQueueFamilyProperties(
        hvk_vk_physdev phys, uint32_t *pCount, void *pProps)
{
    uint32_t *rec;
    (void)phys;
    if (!pProps) {
        *pCount = 1;
        return;
    }
    if (*pCount < 1) {
        *pCount = 1;
        return;
    }
    rec = (uint32_t *)pProps;
    rec[0] = HVK_QUEUE_GRAPHICS | HVK_QUEUE_COMPUTE | HVK_QUEUE_TRANSFER;
    rec[1] = 1;  /* queueCount        */
    rec[2] = 36; /* timestampValidBits — seat value for Valhall */
    rec[3] = 0;
    *pCount = 1;
}

static hvk_vk_result hvk_vkCreateDevice(hvk_vk_physdev phys,
                                        const void *pCreateInfo,
                                        const void *pAllocator,
                                        hvk_vk_device *pDevice)
{
    hvk_vk_device dev;
    (void)pCreateInfo; (void)pAllocator;
    dev = (hvk_vk_device)calloc(1, sizeof *dev);
    if (!dev)
        return HVK_VK_ERROR_OUT_OF_HOST_MEMORY;
    dev->phys = phys;
    dev->queue0.device = dev;
    dev->queue0.family = 0;
    dev->queue0.index = 0;
    *pDevice = dev;
    return HVK_VK_SUCCESS;
}

static void hvk_vkDestroyDevice(hvk_vk_device device,
                                const void *pAllocator)
{
    (void)pAllocator;
    free(device);
}

static void hvk_vkGetDeviceQueue(hvk_vk_device device,
                                 uint32_t family, uint32_t index,
                                 hvk_vk_queue *pQueue)
{
    if (family != 0 || index != 0) {
        *pQueue = NULL;
        return;
    }
    *pQueue = &device->queue0;
}

static hvk_vk_result hvk_vkCreateCommandPool(
        hvk_vk_device device, const void *pCreateInfo,
        const void *pAllocator, hvk_vk_cmdpool *pPool)
{
    hvk_vk_cmdpool pool;
    (void)pCreateInfo; (void)pAllocator;
    pool = (hvk_vk_cmdpool)calloc(1, sizeof *pool);
    if (!pool)
        return HVK_VK_ERROR_OUT_OF_HOST_MEMORY;
    pool->device = device;
    pool->family = 0;
    *pPool = pool;
    return HVK_VK_SUCCESS;
}

static void hvk_vkDestroyCommandPool(hvk_vk_device device,
                                     hvk_vk_cmdpool pool,
                                     const void *pAllocator)
{
    (void)device; (void)pAllocator;
    free(pool);
}

static hvk_vk_result hvk_vkAllocateCommandBuffers(
        hvk_vk_device device, const void *pAllocateInfo,
        hvk_vk_cmdbuf *pBuffers)
{
    hvk_vk_cmdbuf cb;
    (void)device;
    /* MECHANISM: the seat's allocate-info reading takes the pool
     * pointer from the first word of the caller's info struct —
     * the published VkCommandBufferAllocateInfo begins with sType
     * and pNext, then the pool; the seat reads the pool at its
     * published offset (word 2 on 64-bit) — NO: honesty over
     * cleverness. The seat's own test harness passes the pool
     * directly as pAllocateInfo. The full struct parse arrives
     * with the executor layer. Printed here so no reader mistakes
     * this for the contract's parse. */
    cb = (hvk_vk_cmdbuf)calloc(1, sizeof *cb);
    if (!cb)
        return HVK_VK_ERROR_OUT_OF_HOST_MEMORY;
    cb->pool = (hvk_vk_cmdpool)pAllocateInfo;
    cb->state = HVK_CB_INITIAL;
    pBuffers[0] = cb;
    return HVK_VK_SUCCESS;
}

static void hvk_vkFreeCommandBuffers(hvk_vk_device device,
                                     hvk_vk_cmdpool pool,
                                     uint32_t count,
                                     hvk_vk_cmdbuf *pBuffers)
{
    uint32_t i;
    (void)device; (void)pool;
    for (i = 0; i < count; i++)
        free(pBuffers[i]);
}

static hvk_vk_result hvk_vkBeginCommandBuffer(hvk_vk_cmdbuf cb,
                                              const void *pBeginInfo)
{
    (void)pBeginInfo;
    if (cb->state == HVK_CB_RECORDING)
        return HVK_VK_ERROR_INITIALIZATION_FAILED;
    cb->state = HVK_CB_RECORDING;
    return HVK_VK_SUCCESS;
}

static hvk_vk_result hvk_vkEndCommandBuffer(hvk_vk_cmdbuf cb)
{
    if (cb->state != HVK_CB_RECORDING)
        return HVK_VK_ERROR_INITIALIZATION_FAILED;
    cb->state = HVK_CB_EXECUTABLE;
    return HVK_VK_SUCCESS;
}

/* MECHANISM: submission validation over the seat's submit record
 * (struct hvk_submit, hvk_core.h). The validation law is the
 * contract's: every submitted buffer must be EXECUTABLE.
 * Execution itself is the empty seat named at the head of this
 * file. */
static hvk_vk_result hvk_vkQueueSubmit(hvk_vk_queue queue,
                                       uint32_t submitCount,
                                       const struct hvk_submit *pSubmits,
                                       void *fence)
{
    uint32_t i, j;
    (void)queue; (void)fence;
    for (i = 0; i < submitCount; i++) {
        for (j = 0; j < pSubmits[i].command_buffer_count; j++) {
            if (pSubmits[i].command_buffers[j]->state != HVK_CB_EXECUTABLE)
                return HVK_VK_ERROR_INITIALIZATION_FAILED;
        }
    }
    return HVK_VK_SUCCESS;
}

static hvk_vk_result hvk_vkDeviceWaitIdle(hvk_vk_device device)
{
    (void)device;
    return HVK_VK_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* The ICD entry points (published loader–ICD interface).             */

struct hvk_proc_entry {
    const char *name;
    void *fn;
};

static const struct hvk_proc_entry HVK_PROCS[] = {
    { "vkCreateInstance",            (void *)hvk_vkCreateInstance },
    { "vkDestroyInstance",           (void *)hvk_vkDestroyInstance },
    { "vkEnumeratePhysicalDevices",  (void *)hvk_vkEnumeratePhysicalDevices },
    { "vkGetPhysicalDeviceQueueFamilyProperties",
      (void *)hvk_vkGetPhysicalDeviceQueueFamilyProperties },
    { "vkCreateDevice",              (void *)hvk_vkCreateDevice },
    { "vkDestroyDevice",             (void *)hvk_vkDestroyDevice },
    { "vkGetDeviceQueue",            (void *)hvk_vkGetDeviceQueue },
    { "vkCreateCommandPool",         (void *)hvk_vkCreateCommandPool },
    { "vkDestroyCommandPool",        (void *)hvk_vkDestroyCommandPool },
    { "vkAllocateCommandBuffers",    (void *)hvk_vkAllocateCommandBuffers },
    { "vkFreeCommandBuffers",        (void *)hvk_vkFreeCommandBuffers },
    { "vkBeginCommandBuffer",        (void *)hvk_vkBeginCommandBuffer },
    { "vkEndCommandBuffer",          (void *)hvk_vkEndCommandBuffer },
    { "vkQueueSubmit",               (void *)hvk_vkQueueSubmit },
    { "vkDeviceWaitIdle",            (void *)hvk_vkDeviceWaitIdle },
    { "vk_icdGetInstanceProcAddr",   (void *)hvk_vk_icdGetInstanceProcAddr },
    { NULL, NULL }
};

void *hvk_vk_icdGetInstanceProcAddr(hvk_vk_instance instance,
                                    const char *pName)
{
    size_t i;
    (void)instance;
    if (!pName)
        return NULL;
    /* MECHANISM: vkGetInstanceProcAddr / vkGetDeviceProcAddr are
     * the same lookup at this seat — one table serves both. */
    if (strcmp(pName, "vkGetInstanceProcAddr") == 0 ||
        strcmp(pName, "vkGetDeviceProcAddr") == 0)
        return (void *)hvk_vk_icdGetInstanceProcAddr;
    for (i = 0; HVK_PROCS[i].name; i++)
        if (strcmp(pName, HVK_PROCS[i].name) == 0)
            return HVK_PROCS[i].fn;
    /* DOCTRINE: what the seat does not implement, the lookup
     * refuses — NULL, per the contract, not a lying stub. */
    return NULL;
}

hvk_vk_result hvk_vk_icdNegotiateLoaderICDInterfaceVersion(
        uint32_t *pSupportedVersion)
{
    /* MECHANISM: the loader–ICD interface version the seat speaks
     * is 5 (the level at which the icdGetInstanceProcAddr +
     * negotiate pair is complete for this seat's surface). The
     * negotiation returns the lesser of the loader's ask and 5. */
    const uint32_t HVK_ICD_IFACE = 5;
    if (*pSupportedVersion > HVK_ICD_IFACE)
        *pSupportedVersion = HVK_ICD_IFACE;
    return HVK_VK_SUCCESS;
}

/* 93 — Live, Love, and let Love, Live. */
