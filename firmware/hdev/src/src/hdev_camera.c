/*
 * 93
 * hdev_camera.c — the camera power law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 */

#include "hdev_camera.h"

int hdev_camera_power_on(hdev_camera *c, const hdev_bus *bus,
                         int cis)
{
    int rc;
    if (!c || !bus) return HDEV_ERR_ARG;
    if (cis < 0 || cis >= HDEV_CIS__COUNT) return HDEV_ERR_ARG;
    c->bus = bus;
    c->cis = cis;

    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_POWER, 1);
    if (rc != HDEV_OK) return rc;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    c->state = HDEV_CAM_POWERED;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_ENABLE, 1);
    if (rc != HDEV_OK) return rc;
    bus->msleep(bus->ctx, 5);
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 1);
    if (rc != HDEV_OK) return rc;
    c->state = HDEV_CAM_STANDBY;
    return HDEV_OK;
}

int hdev_camera_power_off(hdev_camera *c)
{
    const hdev_bus *bus;
    int rc;
    if (!c || !c->bus) return HDEV_ERR_ARG;
    if (c->state == HDEV_CAM_OFF) return HDEV_ERR_STATE;
    bus = c->bus;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_ENABLE, 0);
    if (rc != HDEV_OK) return rc;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_POWER, 0);
    if (rc != HDEV_OK) return rc;
    c->state = HDEV_CAM_OFF;
    return HDEV_OK;
}

int hdev_camera_set_stream(hdev_camera *c, int lanes,
                           unsigned lane_mbps)
{
    if (!c) return HDEV_ERR_ARG;
    if (c->state != HDEV_CAM_STANDBY) return HDEV_ERR_STATE;
    if (lanes < 1 || lanes > 4) return HDEV_ERR_ARG;
    /* The contract's rate window for this sensor class; the
     * per-sensor PLL truth is the register seat's extraction. */
    if (lane_mbps < 100 || lane_mbps > 2500) return HDEV_ERR_ARG;
    c->lanes = lanes;
    c->lane_mbps = lane_mbps;
    return HDEV_OK;
}

int hdev_camera_commit(hdev_camera *c)
{
    if (!c) return HDEV_ERR_ARG;
    if (c->state != HDEV_CAM_STANDBY) return HDEV_ERR_STATE;
    /* The empty seat: no sensor register is written here; the
     * per-CIS register maps were not extracted in this strike. */
    return HDEV_ERR_NO_EXECUTOR;
}

/* 93 — Live, Love, and let Love, Live. */
