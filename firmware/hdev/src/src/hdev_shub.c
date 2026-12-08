/*
 * 93
 * hdev_shub.c — the sensor-hub contract law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 */

#include "hdev_shub.h"

#include <string.h>

static int type_is_vector(int t)
{
    return t == HDEV_SNS_ACCELEROMETER || t == HDEV_SNS_GYROSCOPE ||
           t == HDEV_SNS_MAGNETOMETER;
}

static int32_t rd_i32(const uint8_t *p)
{
    return (int32_t)((uint32_t)p[0] | ((uint32_t)p[1] << 8) |
                     ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24));
}

int hdev_shub_enable(hdev_shub *s, int type)
{
    if (!s || type < 0 || type >= HDEV_SNS__COUNT)
        return HDEV_ERR_ARG;
    s->enabled[type] = 1;
    return HDEV_OK;
}

int hdev_shub_disable(hdev_shub *s, int type)
{
    if (!s || type < 0 || type >= HDEV_SNS__COUNT)
        return HDEV_ERR_ARG;
    s->enabled[type] = 0;
    return HDEV_OK;
}

int hdev_shub_is_enabled(const hdev_shub *s, int type)
{
    if (!s || type < 0 || type >= HDEV_SNS__COUNT) return 0;
    return s->enabled[type] ? 1 : 0;
}

int hdev_shub_decode(hdev_shub *s, const uint8_t *frame,
                     size_t len, hdev_sensor_sample *out)
{
    int type;
    size_t want;
    if (!s || !frame || !out) return HDEV_ERR_ARG;
    if (len < 2) return HDEV_ERR_ARG;
    type = frame[0];
    if (type < 0 || type >= HDEV_SNS__COUNT) return HDEV_ERR_ARG;
    if (!s->enabled[type]) return HDEV_ERR_STATE;
    want = 2 + (type_is_vector(type) ? 12 : 4) + 4;
    if ((size_t)frame[1] != len - 2 || len != want)
        return HDEV_ERR_ARG;
    memset(out, 0, sizeof *out);
    out->type = type;
    out->x = rd_i32(frame + 2);
    if (type_is_vector(type)) {
        out->y = rd_i32(frame + 6);
        out->z = rd_i32(frame + 10);
        out->timestamp_ms = (uint32_t)rd_i32(frame + 14);
    } else {
        out->timestamp_ms = (uint32_t)rd_i32(frame + 6);
    }
    return HDEV_OK;
}

/* 93 — Live, Love, and let Love, Live. */
