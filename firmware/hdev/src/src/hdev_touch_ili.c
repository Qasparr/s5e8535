/*
 * 93
 * hdev_touch_ili.c — the ILI9881x seat's power law.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 */

#include "hdev_touch_ili.h"

int hdev_ili_power_on(hdev_touch_ili *t, const hdev_bus *bus)
{
    int rc;
    if (!t || !bus) return HDEV_ERR_ARG;
    t->bus = bus;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_ENABLE, 1);
    if (rc != HDEV_OK) return rc;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    bus->msleep(bus->ctx, 10);
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 1);
    if (rc != HDEV_OK) return rc;
    bus->msleep(bus->ctx, 10);
    t->state = HDEV_ILI_POWERED;
    return HDEV_OK;
}

int hdev_ili_power_off(hdev_touch_ili *t)
{
    int rc;
    if (!t || !t->bus) return HDEV_ERR_ARG;
    if (t->state == HDEV_ILI_OFF) return HDEV_ERR_STATE;
    rc = t->bus->gpio_write(t->bus->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    rc = t->bus->gpio_write(t->bus->ctx, HDEV_GPIO_ENABLE, 0);
    if (rc != HDEV_OK) return rc;
    t->state = HDEV_ILI_OFF;
    return HDEV_OK;
}

int hdev_ili_probe(hdev_touch_ili *t, uint32_t *chip_id)
{
    (void)chip_id;
    if (!t) return HDEV_ERR_ARG;
    if (t->state != HDEV_ILI_POWERED) return HDEV_ERR_STATE;
    /* The empty seat: identity rides the ILI packet protocol,
     * not extracted in this strike's record. */
    return HDEV_ERR_NO_EXECUTOR;
}

int hdev_ili_read_frame(hdev_touch_ili *t, hdev_touch_frame *out)
{
    (void)out;
    if (!t) return HDEV_ERR_ARG;
    if (t->state != HDEV_ILI_POWERED && t->state != HDEV_ILI_ACTIVE)
        return HDEV_ERR_STATE;
    /* The empty seat, as above: no report is decoded from a
     * protocol this strike did not extract. */
    return HDEV_ERR_NO_EXECUTOR;
}

/* 93 — Live, Love, and let Love, Live. */
