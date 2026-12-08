/*
 * 93
 * hdev_camera.h — the house camera contract, Exynos IS seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE SEATS, as the tree documents them (a14x DTS census —
 * the samsung,exynos-is-cis-* nodes): image sensors JN1, 3L6,
 * HI1336, GC02M1, GC02M2 (macro), SC201 (macro); the GT9778
 * actuator; EEPROM companions (rear, rear4, front OTP). The
 * ISP side is the tree's Exynos IS / camif family
 * (samsung,camif-wdma and its kin).
 * MECHANISM: this module holds the sensor power law — the
 *   ordered bringing-up every CIS in this family answers to
 *   (rails, clock, reset, standby) as a state machine over the
 *   bus lines — and the stream contract (lanes, lane rate) as
 *   validated parameters.
 * DOCTRINE: each sensor's register protocol (its I2C register
 *   map, mode tables, PLL settings) is that sensor's own and
 *   was not extracted in this strike's record: register
 *   issuance is the named empty seat, per sensor, in the open.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_CAMERA_H
#define HDEV_CAMERA_H

#include "hdev_bus.h"

enum hdev_cis {
    HDEV_CIS_JN1 = 0,     /* main wide seat                    */
    HDEV_CIS_S3L6,        /* "3l6" in the tree's spelling      */
    HDEV_CIS_HI1336,
    HDEV_CIS_GC02M1,
    HDEV_CIS_GC02M2_MACRO,
    HDEV_CIS_SC201_MACRO,
    HDEV_CIS__COUNT
};

enum hdev_cam_state {
    HDEV_CAM_OFF = 0,
    HDEV_CAM_POWERED,     /* rails + clock, reset held         */
    HDEV_CAM_STANDBY,     /* reset released; registers owed    */
    HDEV_CAM_STREAMING    /* reserved: the register seat's word */
};

typedef struct {
    const hdev_bus *bus;
    int cis;
    enum hdev_cam_state state;
    int lanes;            /* MIPI CSI lanes, 1..4              */
    unsigned lane_mbps;   /* per-lane rate, contract-checked   */
} hdev_camera;

/* The power law: POWER (rails) high, ENABLE (the MCLK seat)
 * high, settle, RESET released. Lands in STANDBY. */
int hdev_camera_power_on(hdev_camera *c, const hdev_bus *bus,
                         int cis);
int hdev_camera_power_off(hdev_camera *c);

/* Validate and hold the stream shape. STREAMING itself is the
 * register seat's word and is not given here. */
int hdev_camera_set_stream(hdev_camera *c, int lanes,
                           unsigned lane_mbps);

/* The empty seat: sensor register issuance. */
int hdev_camera_commit(hdev_camera *c);

#endif /* HDEV_CAMERA_H */

/* 93 — Live, Love, and let Love, Live. */
