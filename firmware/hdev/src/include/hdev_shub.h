/*
 * 93
 * hdev_shub.h — the house sensor contract, SHUB seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE SEAT, as the tree documents it (a14x DTS; drivers/
 * sensorhub): the board declares a sensor hub — node
 * compatible "shub" with seven "samsung,sensor-module"
 * children — and the kernel tree carries Samsung's SHUB stack
 * (drivers/sensorhub/, LSI backend shub_lsi) whose sensor/
 * directory names the types the hub serves: accelerometer,
 * gyroscope, magnetometer, light, proximity, pressure, and
 * their kin (orientation, step, motion, thermistor).
 * DOCTRINE — the honest boundary of this seat: the physical
 *   sensor silicon sits BEHIND the hub's own processor. The
 *   kernel tree names the hub and the types; it does not name
 *   the accelerometer or gyroscope parts, and this module does
 *   not guess them: the physical parts are NOT DETERMINED
 *   BY TREE, printed here at the seat's head.
 * MECHANISM: the contract is the hub channel as the kernel
 *   side keeps it — enable/disable per type, and framed
 *   samples rising from the hub. The frame below is the house
 *   contract's framing for that channel ([type][len][payload],
 *   little-endian payload fields); the hub's wire framing is
 *   the hub firmware's own and is the named sub-seat.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_SHUB_H
#define HDEV_SHUB_H

#include "hdev_bus.h"

/* The types the tree's sensor/ directory names. */
enum hdev_sensor_type {
    HDEV_SNS_ACCELEROMETER = 0,
    HDEV_SNS_GYROSCOPE,
    HDEV_SNS_MAGNETOMETER,
    HDEV_SNS_LIGHT,
    HDEV_SNS_PROXIMITY,
    HDEV_SNS_PRESSURE,
    HDEV_SNS_STEP,
    HDEV_SNS__COUNT
};

/* A decoded sample. Vector types fill x/y/z in their native
 * units (the hub's scaling is the hub's seat); scalars fill x. */
typedef struct {
    int type;
    int32_t x, y, z;
    uint32_t timestamp_ms;
} hdev_sensor_sample;

typedef struct {
    uint8_t enabled[HDEV_SNS__COUNT];
} hdev_shub;

int hdev_shub_enable(hdev_shub *s, int type);
int hdev_shub_disable(hdev_shub *s, int type);
int hdev_shub_is_enabled(const hdev_shub *s, int type);

/* Decode one house-framed sample. A frame for a type that is
 * not enabled is refused: the hub does not speak for sensors
 * the house has not asked after. Vector payloads are three
 * int32; scalar payloads one int32; a trailing uint32 is the
 * timestamp in both. */
int hdev_shub_decode(hdev_shub *s, const uint8_t *frame,
                     size_t len, hdev_sensor_sample *out);

#endif /* HDEV_SHUB_H */

/* 93 — Live, Love, and let Love, Live. */
