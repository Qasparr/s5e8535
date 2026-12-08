/*
 * 93
 * hdev_nfc.h — the house NFC contract, PN547 seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE PART, as the tree documents it (a14x DTS node pn547@2B,
 * board revisions r02 and later; drivers/nfc/pn547.c):
 *   - NXP PN547 NFC controller, I2C address 0x2B, control lines
 *     by name: ven-gpio (enable), firm-gpio (firmware download),
 *     irq-gpio, clk_req-gpio; ap_vendor "slsi"; an nfc_pvdd
 *     supply.
 *   - The tree's driver is a transport with a power contract:
 *     the PN547_SET_PWR ioctl (magic 0xE9) takes 0 = off,
 *     1 = on, 2 = on with firmware download, and its mode switch
 *     names the postures MODE_POWER_OFF / MODE_POWER_ON /
 *     MODE_FW_DWNLD_WITH_VEN / MODE_POWER_RESET and their kin.
 * MECHANISM: this module holds the power law (VEN and FIRM
 *   sequencing, including the download posture's extracted
 *   timing) and the NCI transport contract over I2C — whole
 *   frames out, header-then-payload reads, the frame's own
 *   length field judged before a byte of payload is trusted.
 * DOCTRINE: the NCI protocol above the transport (discovery,
 *   routing, the eSE seats the tree's ioctls also serve) is not
 *   this module's claim; the transport carries frames and the
 *   power law, and the CORE_RESET notification patterns the
 *   tree's header defines are recognised, not interpreted.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_NFC_H
#define HDEV_NFC_H

#include "hdev_bus.h"

#define HDEV_PN547_I2C_ADDR  0x2B

/* SET_PWR argument values, as the tree's ioctl switches on them. */
enum hdev_nfc_power {
    HDEV_NFC_OFF = 0,
    HDEV_NFC_ON = 1,
    HDEV_NFC_FW_DOWNLOAD = 2
};

enum hdev_nfc_state {
    HDEV_NFC_ST_OFF = 0,
    HDEV_NFC_ST_ON,
    HDEV_NFC_ST_DOWNLOAD
};

typedef struct {
    const hdev_bus *bus;
    enum hdev_nfc_state state;
} hdev_nfc;

/* The power law. OFF drops VEN and FIRM. ON raises VEN.
 * FW_DOWNLOAD is the tree's extracted sequence for SET_PWR
 * arg 2: power on (VEN high), FIRM high, 4.9–5.0 ms, power
 * off, 4.9–5.0 ms — and then the mode's completion as the
 * driver's MODE_FW_DWNLD_WITH_VEN names it: VEN rises again
 * with FIRM held, and the part stands in download posture. */
int hdev_nfc_set_power(hdev_nfc *n, const hdev_bus *bus,
                       enum hdev_nfc_power mode);

/* NCI transport. A frame is [hdr0 hdr1 len payload...]; the
 * write refuses a frame whose length byte disagrees with its
 * size. The read takes the 3-byte header first and trusts its
 * length field only within the caller's buffer. ON state only
 * (the download posture speaks the loader's protocol, which is
 * the loader's seat, not this contract's). */
int hdev_nfc_write_frame(hdev_nfc *n, const uint8_t *frame,
                         size_t len);
int hdev_nfc_read_frame(hdev_nfc *n, uint8_t *buf, size_t cap,
                        size_t *out_len);

/* The CORE_RESET notification patterns pn547.h defines
 * (CORE_RESET_NTF_NO_CLOCK / _CLOCK_LOST ride in its packed
 * constants): recognised at the frame's head. */
int hdev_nfc_is_core_reset_ntf(const uint8_t *frame, size_t len);

#endif /* HDEV_NFC_H */

/* 93 — Live, Love, and let Love, Live. */
