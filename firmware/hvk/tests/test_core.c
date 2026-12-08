/*
 * 93
 * test_core.c — the HVK core seat's battery, driven entirely
 * through the published ICD entry points (the loader's road), so
 * what is tested is the contract surface, not the internals.
 * Also exercises both shims: the gralloc seat end-to-end (alloc,
 * lock, write, read back, unlock, free) and the DRM probe's
 * honest answers (a real node if the chamber has one; a clean
 * refusal for a node that does not exist).
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Anno V:xii e.n. — Method of Science, Aim of Religion.
 */

#include "hvk_core.h"
#include "hvk_vk_min.h"
#include "shim_gralloc.h"
#include "shim_drm.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;
static int checks = 0;

#define CHECK(cond, name) do { \
    checks++; \
    if (!(cond)) { failures++; \
        printf("FAIL: %s (line %d)\n", name, __LINE__); } \
} while (0)

typedef hvk_vk_result (*pfn_create_instance)(const void *, const void *,
                                             hvk_vk_instance *);
typedef void (*pfn_destroy_instance)(hvk_vk_instance, const void *);
typedef hvk_vk_result (*pfn_enum_phys)(hvk_vk_instance, uint32_t *,
                                       hvk_vk_physdev *);
typedef void (*pfn_qfp)(hvk_vk_physdev, uint32_t *, void *);
typedef hvk_vk_result (*pfn_create_device)(hvk_vk_physdev, const void *,
                                           const void *, hvk_vk_device *);
typedef void (*pfn_destroy_device)(hvk_vk_device, const void *);
typedef void (*pfn_get_queue)(hvk_vk_device, uint32_t, uint32_t,
                              hvk_vk_queue *);
typedef hvk_vk_result (*pfn_create_pool)(hvk_vk_device, const void *,
                                         const void *, hvk_vk_cmdpool *);
typedef void (*pfn_destroy_pool)(hvk_vk_device, hvk_vk_cmdpool,
                                 const void *);
typedef hvk_vk_result (*pfn_alloc_cb)(hvk_vk_device, const void *,
                                      hvk_vk_cmdbuf *);
typedef void (*pfn_free_cb)(hvk_vk_device, hvk_vk_cmdpool, uint32_t,
                            hvk_vk_cmdbuf *);
typedef hvk_vk_result (*pfn_begin_cb)(hvk_vk_cmdbuf, const void *);
typedef hvk_vk_result (*pfn_end_cb)(hvk_vk_cmdbuf);
typedef hvk_vk_result (*pfn_submit)(hvk_vk_queue, uint32_t,
                                    const struct hvk_submit *, void *);
typedef hvk_vk_result (*pfn_wait_idle)(hvk_vk_device);

#define GPA(name) hvk_vk_icdGetInstanceProcAddr(NULL, name)

int main(void)
{
    const hvk_physical_device_desc *d = hvk_mali_g68mp2_desc();
    uint32_t ver;
    pfn_create_instance create_instance;
    pfn_destroy_instance destroy_instance;
    pfn_enum_phys enum_phys;
    pfn_qfp qfp;
    pfn_create_device create_device;
    pfn_destroy_device destroy_device;
    pfn_get_queue get_queue;
    pfn_create_pool create_pool;
    pfn_destroy_pool destroy_pool;
    pfn_alloc_cb alloc_cb;
    pfn_free_cb free_cb;
    pfn_begin_cb begin_cb;
    pfn_end_cb end_cb;
    pfn_submit submit;
    pfn_wait_idle wait_idle;

    hvk_vk_instance inst = NULL;
    hvk_vk_physdev phys = NULL;
    hvk_vk_device dev = NULL;
    hvk_vk_queue queue = NULL;
    hvk_vk_cmdpool pool = NULL;
    hvk_vk_cmdbuf cb = NULL;
    uint32_t count = 0;
    uint32_t rec[4];
    struct hvk_submit sub;

    /* --- the descriptor --- */
    CHECK(d != NULL, "descriptor exists");
    CHECK(d->vendor_id == 0x13B5u, "vendor is Arm (0x13B5)");
    CHECK(d->shader_core_count == 2, "MP2 = 2 shader cores");
    CHECK(strstr(d->device_name, "Mali-G68") != NULL, "names the G68");

    /* --- ICD negotiation --- */
    ver = 99;
    CHECK(hvk_vk_icdNegotiateLoaderICDInterfaceVersion(&ver)
          == HVK_VK_SUCCESS, "negotiate succeeds");
    CHECK(ver == 5, "negotiate caps at the seat's interface level");
    ver = 3;
    CHECK(hvk_vk_icdNegotiateLoaderICDInterfaceVersion(&ver)
          == HVK_VK_SUCCESS && ver == 3, "negotiate honours a lower ask");

    /* --- proc-addr honesty --- */
    CHECK(GPA("vkCreateInstance") != NULL, "vkCreateInstance present");
    CHECK(GPA("vkQueueSubmit") != NULL, "vkQueueSubmit present");
    CHECK(GPA("vkCreateSwapchainKHR") == NULL,
          "unimplemented surface refuses (NULL), per contract");
    CHECK(GPA("vkNonsense") == NULL, "unknown name refuses");

    create_instance = (pfn_create_instance)GPA("vkCreateInstance");
    destroy_instance = (pfn_destroy_instance)GPA("vkDestroyInstance");
    enum_phys = (pfn_enum_phys)GPA("vkEnumeratePhysicalDevices");
    qfp = (pfn_qfp)GPA("vkGetPhysicalDeviceQueueFamilyProperties");
    create_device = (pfn_create_device)GPA("vkCreateDevice");
    destroy_device = (pfn_destroy_device)GPA("vkDestroyDevice");
    get_queue = (pfn_get_queue)GPA("vkGetDeviceQueue");
    create_pool = (pfn_create_pool)GPA("vkCreateCommandPool");
    destroy_pool = (pfn_destroy_pool)GPA("vkDestroyCommandPool");
    alloc_cb = (pfn_alloc_cb)GPA("vkAllocateCommandBuffers");
    free_cb = (pfn_free_cb)GPA("vkFreeCommandBuffers");
    begin_cb = (pfn_begin_cb)GPA("vkBeginCommandBuffer");
    end_cb = (pfn_end_cb)GPA("vkEndCommandBuffer");
    submit = (pfn_submit)GPA("vkQueueSubmit");
    wait_idle = (pfn_wait_idle)GPA("vkDeviceWaitIdle");

    /* --- instance / device chain --- */
    CHECK(create_instance(NULL, NULL, &inst) == HVK_VK_SUCCESS && inst,
          "instance created");
    CHECK(enum_phys(inst, &count, NULL) == HVK_VK_SUCCESS && count == 1,
          "one physical device");
    count = 1;
    CHECK(enum_phys(inst, &count, &phys) == HVK_VK_SUCCESS && phys,
          "physical device returned");
    count = 0;
    qfp(phys, &count, NULL);
    CHECK(count == 1, "one queue family");
    count = 1;
    memset(rec, 0, sizeof rec);
    qfp(phys, &count, rec);
    CHECK(rec[0] == (HVK_QUEUE_GRAPHICS | HVK_QUEUE_COMPUTE |
                     HVK_QUEUE_TRANSFER),
          "queue family is graphics|compute|transfer");
    CHECK(rec[1] == 1, "one queue in the family");

    CHECK(create_device(phys, NULL, NULL, &dev) == HVK_VK_SUCCESS && dev,
          "device created");
    get_queue(dev, 0, 0, &queue);
    CHECK(queue != NULL, "queue 0 obtained");
    get_queue(dev, 1, 0, &queue);
    CHECK(queue == NULL, "family 1 honestly absent");
    get_queue(dev, 0, 0, &queue);

    /* --- command machinery state law --- */
    CHECK(create_pool(dev, NULL, NULL, &pool) == HVK_VK_SUCCESS && pool,
          "command pool created");
    CHECK(alloc_cb(dev, (const void *)pool, &cb) == HVK_VK_SUCCESS && cb,
          "command buffer allocated");

    sub.command_buffer_count = 1;
    sub.command_buffers = &cb;
    CHECK(submit(queue, 1, &sub, NULL) != HVK_VK_SUCCESS,
          "submit of a never-recorded buffer is refused");
    CHECK(begin_cb(cb, NULL) == HVK_VK_SUCCESS, "begin recording");
    CHECK(submit(queue, 1, &sub, NULL) != HVK_VK_SUCCESS,
          "submit mid-recording is refused");
    CHECK(end_cb(cb) == HVK_VK_SUCCESS, "end recording");
    CHECK(submit(queue, 1, &sub, NULL) == HVK_VK_SUCCESS,
          "submit of an executable buffer validates");
    CHECK(wait_idle(dev) == HVK_VK_SUCCESS, "device wait idle");

    free_cb(dev, pool, 1, &cb);
    destroy_pool(dev, pool, NULL);
    destroy_device(dev, NULL);
    destroy_instance(inst, NULL);

    /* --- gralloc shim, end to end --- */
    {
        hvk_buffer *b = hvk_gralloc_alloc(64, 32, HVK_FORMAT_RGBA_8888,
                                          HVK_USAGE_SW_WRITE_OFTEN);
        uint32_t *px;
        CHECK(b != NULL, "gralloc alloc");
        CHECK(hvk_gralloc_fd(b) >= 0, "gralloc fd shareable");
        CHECK(hvk_gralloc_stride(b) >= 64 * 4, "gralloc stride sane");
        CHECK(hvk_gralloc_size(b) ==
              (uint64_t)hvk_gralloc_stride(b) * 32, "gralloc size");
        px = (uint32_t *)hvk_gralloc_lock(b, 0, 0, 64, 32);
        CHECK(px != NULL, "gralloc lock");
        px[0] = 0xDEADBEEFu;
        px[63] = 0x12345678u;
        CHECK(hvk_gralloc_unlock(b) == 0, "gralloc unlock");
        px = (uint32_t *)hvk_gralloc_lock(b, 0, 0, 64, 32);
        CHECK(px && px[0] == 0xDEADBEEFu && px[63] == 0x12345678u,
              "gralloc contents persist across lock cycles");
        hvk_gralloc_unlock(b);
        CHECK(hvk_gralloc_alloc(0, 0, HVK_FORMAT_RGBA_8888, 0) == NULL,
              "gralloc refuses a zero-size buffer");
        CHECK(hvk_gralloc_alloc(8, 8, 999, 0) == NULL,
              "gralloc refuses an unknown format");
        hvk_gralloc_free(b);
    }

    /* --- DRM shim probe: honest answers only --- */
    {
        hvk_drm_probe probe;
        CHECK(hvk_drm_probe_node("/dev/dri/definitely-not-here",
                                 &probe) == -1,
              "DRM probe refuses a missing node cleanly");
        if (hvk_drm_probe_node("/dev/dri/card0", &probe) == 0 &&
            probe.present)
            printf("DRM node present: %s %u.%u.%u\n", probe.name,
                   probe.version_major, probe.version_minor,
                   probe.version_patchlevel);
        else
            printf("DRM node: none answered in this chamber "
                   "(printed, not failed)\n");
    }

    printf("test_core: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}

/* 93 — Live, Love, and let Love, Live. */
