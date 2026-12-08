/*
 * 93
 * hdev_fingerprint.c — the fingerprint power law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 */

#include "hdev_fingerprint.h"

int hdev_fingerprint_power_on(hdev_fingerprint *f,
                              const hdev_bus *bus)
{
    int rc;
    if (!f || !bus) return HDEV_ERR_ARG;
    f->bus = bus;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_ENABLE, 1);
    if (rc != HDEV_OK) return rc;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    bus->msleep(bus->ctx, 5);
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_RESET, 1);
    if (rc != HDEV_OK) return rc;
    bus->msleep(bus->ctx, 5);
    f->state = HDEV_FP_IDLE;
    return HDEV_OK;
}

int hdev_fingerprint_power_off(hdev_fingerprint *f)
{
    int rc;
    if (!f || !f->bus) return HDEV_ERR_ARG;
    if (f->state == HDEV_FP_OFF) return HDEV_ERR_STATE;
    rc = f->bus->gpio_write(f->bus->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    rc = f->bus->gpio_write(f->bus->ctx, HDEV_GPIO_ENABLE, 0);
    if (rc != HDEV_OK) return rc;
    f->state = HDEV_FP_OFF;
    return HDEV_OK;
}

int hdev_fingerprint_irq_level(hdev_fingerprint *f, int *level)
{
    if (!f || !level) return HDEV_ERR_ARG;
    if (f->state == HDEV_FP_OFF) return HDEV_ERR_STATE;
    return f->bus->gpio_read(f->bus->ctx, HDEV_GPIO_IRQ, level);
}

int hdev_fingerprint_xfer(hdev_fingerprint *f, const uint8_t *tx,
                          uint8_t *rx, size_t len)
{
    if (!f || !tx) return HDEV_ERR_ARG;
    if (f->state != HDEV_FP_IDLE) return HDEV_ERR_STATE;
    if (len == 0 || len > HDEV_FP_MAX_XFER) return HDEV_ERR_ARG;
    return f->bus->spi_xfer(f->bus->ctx, tx, rx, len);
}

/* 93 — Live, Love, and let Love, Live. */
