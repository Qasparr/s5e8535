/*
 * 93
 * hdev_fingerprint.h — the house fingerprint contract, GW3x seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE SEAT, as the tree documents it: the kernel tree carries
 * Samsung's fingerprint stack at drivers/fingerprint/ — the
 * common framework (fingerprint_common*.c, fingerprint_sysfs.c)
 * and the GW3x SPI device seat (gw3x_common.c, gw3x_spidev.c).
 * DOCTRINE — the gap, printed at its coordinate: NO board node
 *   for a fingerprint device stands in the a14x DTS files this
 *   strike read. The stack is in the tree; the board seat is
 *   NOT DETERMINED BY TREE. This module therefore contracts
 *   against the stack's shape (SPI transport, reset and
 *   interrupt lines) and names the board seat as unseated —
 *   it does not place a sensor on a board the tree didn't.
 * MECHANISM: power/reset law over the bus lines and a raw SPI
 *   transfer with length law. The GW3x command vocabulary
 *   (enrol, verify, capture opcodes) lives in the TEE-side
 *   stack the kernel driver serves; it was not extracted in
 *   this strike's record and is the named empty seat.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_FINGERPRINT_H
#define HDEV_FINGERPRINT_H

#include "hdev_bus.h"

/* SPI frame ceiling at this seat: one transfer, bounded. */
#define HDEV_FP_MAX_XFER 4096

enum hdev_fp_state {
    HDEV_FP_OFF = 0,
    HDEV_FP_IDLE,         /* powered, reset released           */
    HDEV_FP_CAPTURING     /* reserved: the command seat's word */
};

typedef struct {
    const hdev_bus *bus;
    enum hdev_fp_state state;
} hdev_fingerprint;

/* Power law: ENABLE high, RESET pulse (assert, hold, release). */
int hdev_fingerprint_power_on(hdev_fingerprint *f,
                              const hdev_bus *bus);
int hdev_fingerprint_power_off(hdev_fingerprint *f);

/* The interrupt line's level — the part's one unsolicited word. */
int hdev_fingerprint_irq_level(hdev_fingerprint *f, int *level);

/* Raw full-duplex transfer, length-judged. The transfer is the
 * transport; what the bytes MEAN is the command seat's. */
int hdev_fingerprint_xfer(hdev_fingerprint *f, const uint8_t *tx,
                          uint8_t *rx, size_t len);

#endif /* HDEV_FINGERPRINT_H */

/* 93 — Live, Love, and let Love, Live. */
