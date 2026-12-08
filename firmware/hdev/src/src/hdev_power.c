/*
 * 93
 * hdev_power.c — the power property law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: range table first, backend second — on reads the
 *   backend's answer is judged before it is returned; on writes
 *   the value is judged before the backend is troubled. Bounds
 *   are the contract's, stated for this device class: pack
 *   voltage within a single-cell Li-ion's world, temperature
 *   within the gauge's reporting world, control currents
 *   within the chargers' envelope the tree's stack serves.
 */

#include "hdev_power.h"

struct prop_law {
    int32_t min, max;
    int writable;
};

static const struct prop_law LAW[HDEV_PSY__COUNT] = {
    [HDEV_PSY_STATUS]  = {0, HDEV_PSY_ST_FULL, 0},
    [HDEV_PSY_CAPACITY] = {0, 100, 0},
    [HDEV_PSY_VOLTAGE_NOW] = {2000000, 5000000, 0},
    [HDEV_PSY_CURRENT_NOW] = {-6000000, 6000000, 0},
    [HDEV_PSY_TEMP] = {-400, 1250, 0},
    [HDEV_PSY_HEALTH] = {0, HDEV_PSY_H_COLD, 0},
    [HDEV_PSY_ONLINE] = {0, 1, 0},
    [HDEV_PSY_PRESENT] = {0, 1, 0},
    [HDEV_PSY_INPUT_CURRENT_LIMIT] = {0, 3000000, 1},
    [HDEV_PSY_CHARGE_TERM_CURRENT] = {0, 1000000, 1},
};

static int judge(int prop, int32_t v)
{
    if (prop < 0 || prop >= HDEV_PSY__COUNT) return HDEV_ERR_ARG;
    if (v < LAW[prop].min || v > LAW[prop].max) return HDEV_ERR_ARG;
    return HDEV_OK;
}

int hdev_power_get(hdev_power *p, const hdev_power_backend *be,
                   int prop, int32_t *value)
{
    int rc;
    if (!p || !be || !be->get || !value) return HDEV_ERR_ARG;
    if (prop < 0 || prop >= HDEV_PSY__COUNT) return HDEV_ERR_ARG;
    p->backend = be;
    rc = be->get(be->ctx, prop, value);
    if (rc != HDEV_OK) return rc;
    /* The answer is judged before it is believed. */
    if (judge(prop, *value) != HDEV_OK) return HDEV_ERR_BUS;
    return HDEV_OK;
}

int hdev_power_set(hdev_power *p, const hdev_power_backend *be,
                   int prop, int32_t value)
{
    int32_t online = 0;
    int rc;
    if (!p || !be || !be->set) return HDEV_ERR_ARG;
    if (prop < 0 || prop >= HDEV_PSY__COUNT) return HDEV_ERR_ARG;
    if (!LAW[prop].writable) return HDEV_ERR_ARG;
    rc = judge(prop, value);
    if (rc != HDEV_OK) return rc;
    /* State law: charge control with no source present is a
     * letter to an empty house — refused before the backend. */
    if (be->get) {
        rc = be->get(be->ctx, HDEV_PSY_ONLINE, &online);
        if (rc != HDEV_OK) return rc;
        if (!online) return HDEV_ERR_STATE;
    }
    p->backend = be;
    return be->set(be->ctx, prop, value);
}

/* --- the standing backend --------------------------------------- */

static int nx_get(void *ctx, int prop, int32_t *value)
{
    (void)ctx; (void)prop; (void)value;
    return HDEV_ERR_NO_EXECUTOR;
}

static int nx_set(void *ctx, int prop, int32_t value)
{
    (void)ctx; (void)prop; (void)value;
    return HDEV_ERR_NO_EXECUTOR;
}

static const hdev_power_backend nx_backend = {
    .ctx = NULL, .get = nx_get, .set = nx_set
};

const hdev_power_backend *hdev_power_no_executor(void)
{
    return &nx_backend;
}

/* 93 — Live, Love, and let Love, Live. */
