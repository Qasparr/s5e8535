/*
 * 93
 * hdev_panel.h — the house display-panel contract, MCD seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE SEAT, as the tree documents it (a14x DTS, in-chamber
 * inventory of 2026-12-07):
 *   - drmpanel node, compatible "samsung,mcd-panel-samsung-drv",
 *     carrying five control lines by name: reset-gpios,
 *     enable-gpios, blen-gpios, vsp-gpios, vsn-gpios.
 *   - panel_drv overlay: per-panel power control, seat
 *     td4160_a14x_00_power_ctrl, whose actions are named in the
 *     tree (iovcc-on / iovcc-off and their kin).
 *   - The panels themselves are the TDDI companions of the touch
 *     seats: nt36672c_a14x_01 (drivers/gpu/drm/samsung/panel/
 *     tft_common/) and the ILI9881C (drivers/gpu/drm/panel/
 *     panel-ilitek-ili9881c.c) — display and touch are one piece
 *     of glass, driven by two contracts.
 * MECHANISM: this module holds the power law — rail order,
 *   reset pulse, state machine — over the bus's GPIO lines.
 * DOCTRINE: the DSI command issuance (panel initialisation
 *   sequence, display-on, brightness over DSI) is the named
 *   empty seat: it belongs to the DRM/KMS executor of the HVK
 *   layer's REAL lane. This module sequences power and holds
 *   the brightness contract; it issues no DSI byte and says so.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_PANEL_H
#define HDEV_PANEL_H

#include "hdev_bus.h"

/* The panel seats the tree names for this family. */
enum hdev_panel_kind {
    HDEV_PANEL_NT36672C_A14X = 0,  /* tft_common/nt36672c_a14x_01 */
    HDEV_PANEL_ILI9881C = 1        /* panel-ilitek-ili9881c       */
};

enum hdev_panel_state {
    HDEV_PANEL_OFF = 0,
    HDEV_PANEL_POWERED,   /* rails up, reset released          */
    HDEV_PANEL_READY,     /* power law complete; DSI seat owes init */
    HDEV_PANEL_ON         /* reserved: only the DSI seat may set it */
};

typedef struct {
    const hdev_bus *bus;
    enum hdev_panel_kind kind;
    enum hdev_panel_state state;
    int brightness;       /* the contract value, 0..255        */
} hdev_panel;

/* The power law, over the drmpanel lines: enable, then the
 * positive and negative rails (vsp, vsn), settle, then the
 * reset pulse (assert, hold, release, hold). Lands in READY
 * with initialisation owed by the DSI seat. The order is the
 * house's reading of the tree's power-control actions; the
 * rail-level timing is a REAL-lane measurement, not seated. */
int hdev_panel_power_on(hdev_panel *p, const hdev_bus *bus,
                        enum hdev_panel_kind kind);
int hdev_panel_power_off(hdev_panel *p);

/* The DSI seat: validates the state, then refuses — the empty
 * seat, named in the open. Brightness is held as a contract
 * value by hdev_panel_set_brightness; its issuance rides this
 * same seat. */
int hdev_panel_display_on(hdev_panel *p);
int hdev_panel_set_brightness(hdev_panel *p, int level);

#endif /* HDEV_PANEL_H */

/* 93 — Live, Love, and let Love, Live. */
