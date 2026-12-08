/*
 * 93
 * hdev_modem.c — the CP interface law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 */

#include "hdev_modem.h"

int hdev_modem_boot(hdev_modem *m, const hdev_bus *bus)
{
    int rc;
    if (!m || !bus) return HDEV_ERR_ARG;
    if (m->state != HDEV_CP_DOWN) return HDEV_ERR_STATE;
    m->bus = bus;
    /* The doorbell: one pulse on the mailbox line. */
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_IRQ, 1);
    if (rc != HDEV_OK) return rc;
    rc = bus->gpio_write(bus->ctx, HDEV_GPIO_IRQ, 0);
    if (rc != HDEV_OK) return rc;
    m->state = HDEV_CP_BOOTING;
    m->open_mask = 0;
    return HDEV_OK;
}

int hdev_modem_cp_ready(hdev_modem *m)
{
    if (!m) return HDEV_ERR_ARG;
    if (m->state != HDEV_CP_BOOTING) return HDEV_ERR_STATE;
    m->state = HDEV_CP_READY;
    return HDEV_OK;
}

int hdev_modem_channel_open(hdev_modem *m, int channel)
{
    if (!m) return HDEV_ERR_ARG;
    if (channel <= HDEV_CP_CH_BOOT || channel >= HDEV_CP_CH__COUNT)
        return HDEV_ERR_ARG;
    if (m->state != HDEV_CP_READY) return HDEV_ERR_STATE;
    if (m->open_mask & (uint8_t)(1u << channel))
        return HDEV_ERR_STATE;
    m->open_mask |= (uint8_t)(1u << channel);
    return HDEV_OK;
}

int hdev_modem_channel_close(hdev_modem *m, int channel)
{
    if (!m) return HDEV_ERR_ARG;
    if (channel <= HDEV_CP_CH_BOOT || channel >= HDEV_CP_CH__COUNT)
        return HDEV_ERR_ARG;
    if (!(m->open_mask & (uint8_t)(1u << channel)))
        return HDEV_ERR_STATE;
    m->open_mask &= (uint8_t)~(1u << channel);
    return HDEV_OK;
}

int hdev_modem_cp_crashed(hdev_modem *m)
{
    if (!m) return HDEV_ERR_ARG;
    if (m->state == HDEV_CP_DOWN) return HDEV_ERR_STATE;
    m->state = HDEV_CP_CRASHED;
    m->open_mask = 0;   /* a crash closes every channel at once */
    return HDEV_OK;
}

int hdev_modem_reset(hdev_modem *m)
{
    if (!m) return HDEV_ERR_ARG;
    if (m->state == HDEV_CP_DOWN) return HDEV_ERR_STATE;
    m->state = HDEV_CP_DOWN;
    m->open_mask = 0;
    return HDEV_OK;
}

/* 93 — Live, Love, and let Love, Live. */
