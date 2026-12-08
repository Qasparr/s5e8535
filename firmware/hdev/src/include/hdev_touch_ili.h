/*
 * 93
 * hdev_touch_ili.h — the second-source touch seat, ILI9881x.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE PART, as the tree documents it (a14x DTS node ilitek@2,
 * board revisions r01 and later): Ilitek ILI9881x-family TDDI,
 * compatible "ilitek,ili9881x-spi", SPI chip-select 2 at
 * 9.6 MHz, firmware seat ili7807_a14x.bin, reset and irq lines
 * named in the node. The tree's driver seat: drivers/input/
 * touchscreen/ilitek/ili9881x/. The identity constants the
 * family answers to stand in its headers (ILI9881_CHIP 0x9881,
 * ILI7807_CHIP 0x7807 — the a14x firmware name seats the 7807
 * as this board's member).
 * MECHANISM: this module holds the seat's power/reset law and
 *   the output contract it shares with the primary seat — the
 *   same hdev_touch_frame, so the glass above never learns
 *   which source is under it.
 * DOCTRINE: the ILI packet protocol (the command framing of
 *   ili9881x_ic.c / ili9881x_spi.c) was not extracted in this
 *   strike's record. Probing the part's identity and reading
 *   its reports ride that protocol: both are the named empty
 *   seat here, refused in the open rather than improvised.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_TOUCH_ILI_H
#define HDEV_TOUCH_ILI_H

#include "hdev_touch.h"

#define HDEV_ILI_SPI_MAX_HZ   9600000u    /* <0x927c00>, ilitek@2 */
#define HDEV_ILI_CHIP_9881    0x9881
#define HDEV_ILI_CHIP_7807    0x7807      /* this board's member  */

enum hdev_ili_state {
    HDEV_ILI_OFF = 0,
    HDEV_ILI_POWERED,     /* reset law walked; protocol owed   */
    HDEV_ILI_ACTIVE       /* reserved: the protocol seat's word */
};

typedef struct {
    const hdev_bus *bus;
    enum hdev_ili_state state;
} hdev_touch_ili;

/* The power/reset law from the node's own lines: reset
 * asserted, held, released, settle. Lands in POWERED with
 * the protocol owed. */
int hdev_ili_power_on(hdev_touch_ili *t, const hdev_bus *bus);
int hdev_ili_power_off(hdev_touch_ili *t);

/* The empty seats: identity probe and report read ride the
 * ILI packet protocol, which this strike did not extract. */
int hdev_ili_probe(hdev_touch_ili *t, uint32_t *chip_id);
int hdev_ili_read_frame(hdev_touch_ili *t, hdev_touch_frame *out);

#endif /* HDEV_TOUCH_ILI_H */

/* 93 — Live, Love, and let Love, Live. */
