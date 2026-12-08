/*
 * 93
 * hdev_power.h — the house power contract, the mapped stack's seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE STACK, as the tree documents it (strike 1's mapping,
 * completed in-chamber; a14x DTS census): Silicon Mitus SM5714
 * MFD (charger "samsung,sm5714-charger", fled, "sm5714-usbpd"),
 * the S2MF301 family at other board revisions (charger,
 * fuelgauge, usbpd), Samsung's battery seats "samsung,s2m-
 * battery" and "samsung,sec-battery", the USB-C seat
 * "samsung,ifconn", and the S2MPU15 / S2MPA05 MFDs. The kernel
 * side lives at drivers/power/supply/ and drivers/battery/
 * (charger / common / core / fuelgauge).
 * MECHANISM: this module is the property contract over that
 *   stack — the power_supply property vocabulary, its ranges,
 *   and its writability law — judged against a backend the
 *   caller seats. Properties are read and written through the
 *   backend vtable and through nothing else.
 * DOCTRINE: the backend that speaks to the real PMICs is the
 *   REAL lane's; the standing backend here refuses, and the
 *   contract law (what may be asked, what may be set, and
 *   within what bounds) is what this module proves.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_POWER_H
#define HDEV_POWER_H

#include "hdev_bus.h"

/* The property vocabulary (the kernel power_supply names). */
enum hdev_psy_prop {
    HDEV_PSY_STATUS = 0,        /* enum hdev_psy_status        */
    HDEV_PSY_CAPACITY,          /* percent, 0..100             */
    HDEV_PSY_VOLTAGE_NOW,       /* microvolts                  */
    HDEV_PSY_CURRENT_NOW,       /* microamps, signed           */
    HDEV_PSY_TEMP,              /* tenths of a degree C        */
    HDEV_PSY_HEALTH,            /* enum hdev_psy_health        */
    HDEV_PSY_ONLINE,            /* 0/1 — a source is present   */
    HDEV_PSY_PRESENT,           /* 0/1 — the battery is in     */
    HDEV_PSY_INPUT_CURRENT_LIMIT, /* microamps, WRITABLE       */
    HDEV_PSY_CHARGE_TERM_CURRENT, /* microamps, WRITABLE       */
    HDEV_PSY__COUNT
};

enum hdev_psy_status {
    HDEV_PSY_ST_UNKNOWN = 0,
    HDEV_PSY_ST_CHARGING,
    HDEV_PSY_ST_DISCHARGING,
    HDEV_PSY_ST_NOT_CHARGING,
    HDEV_PSY_ST_FULL
};

enum hdev_psy_health {
    HDEV_PSY_H_UNKNOWN = 0,
    HDEV_PSY_H_GOOD,
    HDEV_PSY_H_OVERHEAT,
    HDEV_PSY_H_DEAD,
    HDEV_PSY_H_OVERVOLTAGE,
    HDEV_PSY_H_COLD
};

/* The backend: the executor's shape. get/set answer HDEV_OK
 * or a refusal; the contract judges values around them. */
typedef struct {
    void *ctx;
    int (*get)(void *ctx, int prop, int32_t *value);
    int (*set)(void *ctx, int prop, int32_t value);
} hdev_power_backend;

typedef struct {
    const hdev_power_backend *backend;
} hdev_power;

/* Read a property through the contract: the value is
 * range-judged on its way out — a backend that answers a
 * capacity of 140 has not answered; it has erred. */
int hdev_power_get(hdev_power *p, const hdev_power_backend *be,
                   int prop, int32_t *value);

/* Write a property: only the two control properties are
 * writable at this contract, each within its bounds, and a
 * charge-control write while no source is ONLINE is refused
 * by the state law. */
int hdev_power_set(hdev_power *p, const hdev_power_backend *be,
                   int prop, int32_t value);

/* The standing backend: every access refuses HDEV_ERR_NO_
 * EXECUTOR. The contract law around it still judges first. */
const hdev_power_backend *hdev_power_no_executor(void);

#endif /* HDEV_POWER_H */

/* 93 — Live, Love, and let Love, Live. */
