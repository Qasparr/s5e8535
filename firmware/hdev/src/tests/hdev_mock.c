/*
 * 93
 * hdev_mock.c — the recording bus, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: see hdev_mock.h. The register file is keyed
 *   (addr << 8) | reg with auto-increment across a transfer,
 *   which is how the I2C parts in this device family answer.
 *   SPI transfers answer from the same file keyed by the command
 *   byte, so a module's SPI part can be scripted the same way.
 */

#include "hdev_mock.h"

#include <string.h>

static void record(hdev_mock *m, int kind, uint8_t addr, uint8_t reg,
                   const uint8_t *bytes, size_t len)
{
    hdev_txn *t;
    if (m->txn_count >= HDEV_MOCK_MAX_TXN) {
        m->txn_overflow = 1;
        return;
    }
    t = &m->txn[m->txn_count++];
    t->kind = kind;
    t->addr = addr;
    t->reg = reg;
    t->len = len;
    memset(t->bytes, 0, sizeof t->bytes);
    if (bytes && len)
        memcpy(t->bytes, bytes,
               len <= HDEV_MOCK_MAX_BYTES ? len : HDEV_MOCK_MAX_BYTES);
}

static int mk_i2c_write(void *ctx, uint8_t addr7,
                        const uint8_t *buf, size_t len)
{
    hdev_mock *m = ctx;
    size_t i;
    if (m->fail_next) { m->fail_next = 0; return HDEV_ERR_BUS; }
    record(m, TXN_I2C_WRITE, addr7, len ? buf[0] : 0, buf, len);
    /* First byte is the register; the rest land in the file. */
    for (i = 1; i < len; i++)
        m->regs[((unsigned)addr7 << 8) | ((buf[0] + i - 1) & 0xff)] =
            buf[i];
    return HDEV_OK;
}

static int mk_i2c_read_reg(void *ctx, uint8_t addr7, uint8_t reg,
                           uint8_t *buf, size_t len)
{
    hdev_mock *m = ctx;
    size_t i;
    if (m->fail_next) { m->fail_next = 0; return HDEV_ERR_BUS; }
    for (i = 0; i < len; i++)
        buf[i] = m->regs[((unsigned)addr7 << 8) | ((reg + i) & 0xff)];
    record(m, TXN_I2C_READ, addr7, reg, buf, len);
    return HDEV_OK;
}

static int mk_spi_xfer(void *ctx, const uint8_t *tx, uint8_t *rx,
                       size_t len)
{
    hdev_mock *m = ctx;
    size_t i;
    if (m->fail_next) { m->fail_next = 0; return HDEV_ERR_BUS; }
    if (rx && len) {
        uint8_t cmd = len ? tx[0] : 0;
        for (i = 0; i < len; i++)
            rx[i] = m->regs[((unsigned)cmd << 8) | (i & 0xff)];
    }
    record(m, TXN_SPI, len ? tx[0] : 0, 0, tx, len);
    return HDEV_OK;
}

static int mk_gpio_write(void *ctx, int gpio, int value)
{
    hdev_mock *m = ctx;
    uint8_t b = value ? 1 : 0;
    if (m->fail_next) { m->fail_next = 0; return HDEV_ERR_BUS; }
    if (gpio >= 0 && gpio < HDEV_GPIO__COUNT)
        m->gpio_level[gpio] = b;
    record(m, TXN_GPIO_WRITE, (uint8_t)gpio, 0, &b, 1);
    return HDEV_OK;
}

static int mk_gpio_read(void *ctx, int gpio, int *value)
{
    hdev_mock *m = ctx;
    if (gpio >= 0 && gpio < HDEV_GPIO__COUNT)
        *value = m->gpio_level[gpio];
    else
        *value = 0;
    record(m, TXN_GPIO_READ, (uint8_t)gpio, 0, NULL, 0);
    return HDEV_OK;
}

static void mk_msleep(void *ctx, unsigned ms)
{
    hdev_mock *m = ctx;
    m->clock_ms += ms;
    record(m, TXN_SLEEP, 0, 0, NULL, ms);
}

static uint64_t mk_now_ms(void *ctx)
{
    return ((hdev_mock *)ctx)->clock_ms;
}

void hdev_mock_init(hdev_mock *m)
{
    memset(m, 0, sizeof *m);
    m->bus.ctx = m;
    m->bus.i2c_write = mk_i2c_write;
    m->bus.i2c_read_reg = mk_i2c_read_reg;
    m->bus.spi_xfer = mk_spi_xfer;
    m->bus.gpio_write = mk_gpio_write;
    m->bus.gpio_read = mk_gpio_read;
    m->bus.msleep = mk_msleep;
    m->bus.now_ms = mk_now_ms;
}

void hdev_mock_seed(hdev_mock *m, uint8_t addr, uint8_t reg,
                    const uint8_t *bytes, size_t len)
{
    size_t i;
    for (i = 0; i < len; i++)
        m->regs[((unsigned)addr << 8) | ((reg + i) & 0xff)] = bytes[i];
}

uint8_t hdev_mock_reg(const hdev_mock *m, uint8_t addr, uint8_t reg)
{
    return m->regs[((unsigned)addr << 8) | reg];
}

void hdev_mock_clear_transcript(hdev_mock *m)
{
    m->txn_count = 0;
    m->txn_overflow = 0;
}

/* 93 — Live, Love, and let Love, Live. */
