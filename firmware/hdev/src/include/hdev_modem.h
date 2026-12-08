/*
 * 93
 * hdev_modem.h — the house modem contract, Exynos CP seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE SEAT, as the tree documents it (a14x DTS census):
 *   "samsung,exynos-cp" with its two companions,
 *   "samsung,exynos-cp-shmem" (the shared-memory regions) and
 *   "samsung,exynos-cp-mailbox" (the doorbell) — the Shannon
 *   CP of the Exynos 1330 speaks to the AP across shared
 *   memory rung by a mailbox, and "samsung,exynos-dit" and
 *   the GNSS mailbox stand beside it in the same census.
 * MECHANISM: this module holds the interface law — the boot
 *   handshake states and the channel vocabulary — over the
 *   doorbell line. Channels are named seats; a channel may be
 *   opened only in READY, and the crash path is a first-class
 *   state, not an exception.
 * DOCTRINE: the IPC framing inside the shared regions (the
 *   CP's message formats) is the modem stack's own and was
 *   not extracted in this strike's record: payload issuance
 *   is the named empty seat. What is seated is the law every
 *   payload must live under.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_MODEM_H
#define HDEV_MODEM_H

#include "hdev_bus.h"

/* The channel vocabulary over the shmem seat. */
enum hdev_cp_channel {
    HDEV_CP_CH_BOOT = 0,   /* the handshake itself              */
    HDEV_CP_CH_FMT,        /* formatted IPC (AT-class traffic)  */
    HDEV_CP_CH_RAW,        /* raw IPC (network data path)       */
    HDEV_CP_CH_LOG,        /* CP logging                        */
    HDEV_CP_CH__COUNT
};

enum hdev_cp_state {
    HDEV_CP_DOWN = 0,
    HDEV_CP_BOOTING,       /* doorbell rung; CP not yet ready   */
    HDEV_CP_READY,         /* CP announced itself over BOOT     */
    HDEV_CP_CRASHED        /* a first-class state, per the law  */
};

typedef struct {
    const hdev_bus *bus;
    enum hdev_cp_state state;
    uint8_t open_mask;     /* one bit per channel               */
} hdev_modem;

/* DOWN -> BOOTING: ring the mailbox doorbell (the bus's IRQ
 * line, driven as an output at this seat). */
int hdev_modem_boot(hdev_modem *m, const hdev_bus *bus);

/* The CP's answer, as the AP side learns it: BOOTING -> READY.
 * In the running system this arrives as the mailbox interrupt;
 * at this contract's seat it is the event the interrupt means. */
int hdev_modem_cp_ready(hdev_modem *m);

/* Channels open only in READY; BOOT is the handshake's own and
 * is never opened by hand. */
int hdev_modem_channel_open(hdev_modem *m, int channel);
int hdev_modem_channel_close(hdev_modem *m, int channel);

/* Any state above DOWN may fall to CRASHED; CRASHED returns
 * only through DOWN (a fresh boot), never by wishing. */
int hdev_modem_cp_crashed(hdev_modem *m);
int hdev_modem_reset(hdev_modem *m);

#endif /* HDEV_MODEM_H */

/* 93 — Live, Love, and let Love, Live. */
