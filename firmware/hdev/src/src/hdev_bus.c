/*
 * 93
 * hdev_bus.c — the empty seat, seated honestly.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: a bus whose every issuance entry point returns
 *   HDEV_ERR_NO_EXECUTOR. Modules bound to it can be constructed,
 *   their state law walked, their refusal paths proven — and no
 *   byte ever leaves toward a part. Time is answered from a
 *   simple monotonic counter the tests may advance by sleeping:
 *   msleep here advances the counter and nothing else.
 * DOCTRINE: this file is the layer's honesty made executable.
 *   A REAL-lane backend (i2c-dev, spidev, gpiochip issuance) is
 *   written against this same vtable when hardware verification
 *   seats it; until then the seat stands empty and says so.
 */

#include "hdev_bus.h"

typedef struct {
    uint64_t clock_ms;
} noexec_ctx;

static int nx_i2c_write(void *ctx, uint8_t addr7,
                        const uint8_t *buf, size_t len)
{
    (void)ctx; (void)addr7; (void)buf; (void)len;
    return HDEV_ERR_NO_EXECUTOR;
}

static int nx_i2c_read_reg(void *ctx, uint8_t addr7, uint8_t reg,
                           uint8_t *buf, size_t len)
{
    (void)ctx; (void)addr7; (void)reg; (void)buf; (void)len;
    return HDEV_ERR_NO_EXECUTOR;
}

static int nx_spi_xfer(void *ctx, const uint8_t *tx, uint8_t *rx,
                       size_t len)
{
    (void)ctx; (void)tx; (void)rx; (void)len;
    return HDEV_ERR_NO_EXECUTOR;
}

static int nx_gpio_write(void *ctx, int gpio, int value)
{
    (void)ctx; (void)gpio; (void)value;
    return HDEV_ERR_NO_EXECUTOR;
}

static int nx_gpio_read(void *ctx, int gpio, int *value)
{
    (void)ctx; (void)gpio; (void)value;
    return HDEV_ERR_NO_EXECUTOR;
}

static void nx_msleep(void *ctx, unsigned ms)
{
    ((noexec_ctx *)ctx)->clock_ms += ms;
}

static uint64_t nx_now_ms(void *ctx)
{
    return ((noexec_ctx *)ctx)->clock_ms;
}

static noexec_ctx nx_ctx;
static const hdev_bus nx_bus = {
    .ctx = &nx_ctx,
    .i2c_write = nx_i2c_write,
    .i2c_read_reg = nx_i2c_read_reg,
    .spi_xfer = nx_spi_xfer,
    .gpio_write = nx_gpio_write,
    .gpio_read = nx_gpio_read,
    .msleep = nx_msleep,
    .now_ms = nx_now_ms,
};

const hdev_bus *hdev_bus_no_executor(void)
{
    return &nx_bus;
}

/* 93 — Live, Love, and let Love, Live. */
