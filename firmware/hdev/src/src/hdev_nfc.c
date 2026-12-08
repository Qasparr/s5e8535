/*
 * 93
 * hdev_nfc.c — the PN547 power law and transport, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: VEN rides the bus's ENABLE line, FIRM the POWER
 *   line, IRQ the IRQ line — the DTS names four lines (ven,
 *   firm, irq, clk_req); clk_req is the part's clock request
 *   output and is read, never driven, so it has no seat here.
 *   Sleeps in the download sequence are the tree's own
 *   usleep_range(4900, 5000) — 5 ms at this layer's grain.
 */

#include "hdev_nfc.h"

#include <string.h>

#define NFC_VEN  HDEV_GPIO_ENABLE
#define NFC_FIRM HDEV_GPIO_POWER

int hdev_nfc_set_power(hdev_nfc *n, const hdev_bus *bus,
                       enum hdev_nfc_power mode)
{
    int rc;
    if (!n || !bus) return HDEV_ERR_ARG;
    n->bus = bus;

    switch (mode) {
    case HDEV_NFC_OFF:
        rc = bus->gpio_write(bus->ctx, NFC_VEN, 0);
        if (rc != HDEV_OK) return rc;
        rc = bus->gpio_write(bus->ctx, NFC_FIRM, 0);
        if (rc != HDEV_OK) return rc;
        n->state = HDEV_NFC_ST_OFF;
        return HDEV_OK;

    case HDEV_NFC_ON:
        rc = bus->gpio_write(bus->ctx, NFC_FIRM, 0);
        if (rc != HDEV_OK) return rc;
        rc = bus->gpio_write(bus->ctx, NFC_VEN, 1);
        if (rc != HDEV_OK) return rc;
        bus->msleep(bus->ctx, 5);
        n->state = HDEV_NFC_ST_ON;
        return HDEV_OK;

    case HDEV_NFC_FW_DOWNLOAD:
        /* The extracted head (pn547.c, SET_PWR arg 2):
         * set_pd(ON); firm = 1; sleep 4.9–5.0 ms; set_pd(OFF);
         * sleep 4.9–5.0 ms. */
        rc = bus->gpio_write(bus->ctx, NFC_VEN, 1);
        if (rc != HDEV_OK) return rc;
        rc = bus->gpio_write(bus->ctx, NFC_FIRM, 1);
        if (rc != HDEV_OK) return rc;
        bus->msleep(bus->ctx, 5);
        rc = bus->gpio_write(bus->ctx, NFC_VEN, 0);
        if (rc != HDEV_OK) return rc;
        bus->msleep(bus->ctx, 5);
        /* The mode's completion (MODE_FW_DWNLD_WITH_VEN):
         * VEN rises with FIRM held — download posture. */
        rc = bus->gpio_write(bus->ctx, NFC_VEN, 1);
        if (rc != HDEV_OK) return rc;
        n->state = HDEV_NFC_ST_DOWNLOAD;
        return HDEV_OK;
    }
    return HDEV_ERR_ARG;
}

int hdev_nfc_write_frame(hdev_nfc *n, const uint8_t *frame,
                         size_t len)
{
    if (!n || !frame) return HDEV_ERR_ARG;
    if (n->state != HDEV_NFC_ST_ON) return HDEV_ERR_STATE;
    /* The frame judges itself first: an NCI frame is at least
     * its 3-byte header, and the length byte is the payload's
     * measure — a frame that disagrees with itself is refused
     * before the bus hears of it. */
    if (len < 3) return HDEV_ERR_ARG;
    if ((size_t)frame[2] != len - 3) return HDEV_ERR_ARG;
    return n->bus->i2c_write(n->bus->ctx, HDEV_PN547_I2C_ADDR,
                             frame, len);
}

int hdev_nfc_read_frame(hdev_nfc *n, uint8_t *buf, size_t cap,
                        size_t *out_len)
{
    size_t total;
    int rc;
    if (!n || !buf || !out_len) return HDEV_ERR_ARG;
    if (n->state != HDEV_NFC_ST_ON) return HDEV_ERR_STATE;
    if (cap < 3) return HDEV_ERR_ARG;
    /* The bus's register-read with reg 0 is this layer's frame
     * window: the part presents the pending frame's head. */
    rc = n->bus->i2c_read_reg(n->bus->ctx, HDEV_PN547_I2C_ADDR, 0,
                              buf, 3);
    if (rc != HDEV_OK) return rc;
    total = 3 + (size_t)buf[2];
    if (total > cap) return HDEV_ERR_ARG;
    if (total > 3) {
        rc = n->bus->i2c_read_reg(n->bus->ctx, HDEV_PN547_I2C_ADDR,
                                  3, buf + 3, total - 3);
        if (rc != HDEV_OK) return rc;
    }
    *out_len = total;
    return HDEV_OK;
}

int hdev_nfc_is_core_reset_ntf(const uint8_t *frame, size_t len)
{
    /* NCI CORE_RESET_NTF: MT=notification (0x60), GID=core (0),
     * OID=0x00. The tree's header packs the full expected
     * sequences (CORE_RESET_NTF_NO_CLOCK 0x00205FD100A0 and its
     * kin) for its own strict check; this contract recognises
     * the notification's head and claims no more. */
    if (!frame || len < 3) return 0;
    return frame[0] == 0x60 && frame[1] == 0x00 && frame[2] >= 0x01;
}

/* 93 — Live, Love, and let Love, Live. */
