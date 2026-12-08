/*
 * 93
 * test_seats.c — the contract-seat batteries.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: one battery, seven seats — panel, ILI touch,
 *   audio, sensor hub, camera, fingerprint, power, modem.
 *   Each seat is judged on what it claims: its power law's
 *   transcript where it walks lines, its validation and state
 *   law where it holds a contract, and its empty seat's honest
 *   refusal where issuance is not its to give.
 */

#include "hdev_panel.h"
#include "hdev_touch_ili.h"
#include "hdev_audio.h"
#include "hdev_shub.h"
#include "hdev_camera.h"
#include "hdev_fingerprint.h"
#include "hdev_power.h"
#include "hdev_modem.h"
#include "hdev_mock.h"

#include <stdio.h>
#include <string.h>

static int checks, failures;
#define CHECK(cond, name) do { \
    checks++; \
    if (cond) { printf("  ok %2d  %s\n", checks, name); } \
    else { failures++; printf("  FAIL %2d  %s\n", checks, name); } \
} while (0)

static int txn_gpio(const hdev_mock *m, size_t i, int line, int val)
{
    return i < m->txn_count && m->txn[i].kind == TXN_GPIO_WRITE &&
           m->txn[i].addr == (uint8_t)line &&
           m->txn[i].bytes[0] == (uint8_t)val;
}

/* A power backend that answers from a small store. */
typedef struct { int32_t v[HDEV_PSY__COUNT]; } store_ctx;
static int store_get(void *ctx, int prop, int32_t *value)
{
    *value = ((store_ctx *)ctx)->v[prop];
    return HDEV_OK;
}
static int store_set(void *ctx, int prop, int32_t value)
{
    ((store_ctx *)ctx)->v[prop] = value;
    return HDEV_OK;
}

int main(void)
{
    hdev_mock mock;
    hdev_mock_init(&mock);

    printf("hdev seats battery — panel, ili, audio, shub,\n");
    printf("  camera, fingerprint, power, modem\n");

    /* --- panel ------------------------------------------------ */
    {
        hdev_panel p;
        memset(&p, 0, sizeof p);
        hdev_mock_clear_transcript(&mock);
        CHECK(hdev_panel_power_on(&p, &mock.bus,
                                  HDEV_PANEL_NT36672C_A14X) == HDEV_OK,
              "panel: power law completes");
        CHECK(txn_gpio(&mock, 0, HDEV_GPIO_ENABLE, 1) &&
              txn_gpio(&mock, 2, HDEV_GPIO_POWER, 1) &&
              txn_gpio(&mock, 4, HDEV_GPIO_RESET, 0) &&
              txn_gpio(&mock, 6, HDEV_GPIO_RESET, 1),
              "panel: transcript walks enable, rails, reset pulse");
        CHECK(p.state == HDEV_PANEL_READY, "panel: lands in READY");
        CHECK(hdev_panel_display_on(&p) == HDEV_ERR_NO_EXECUTOR &&
              p.state == HDEV_PANEL_READY,
              "panel: display-on meets the DSI empty seat, state holds");
        CHECK(hdev_panel_set_brightness(&p, 200) == HDEV_OK &&
              p.brightness == 200, "panel: brightness held as contract");
        CHECK(hdev_panel_set_brightness(&p, 256) == HDEV_ERR_ARG,
              "panel: brightness beyond 255 refused");
        CHECK(hdev_panel_power_off(&p) == HDEV_OK &&
              p.state == HDEV_PANEL_OFF, "panel: power off mirrors the law");
    }

    /* --- ILI touch -------------------------------------------- */
    {
        hdev_touch_ili t;
        uint32_t id = 0;
        memset(&t, 0, sizeof t);
        CHECK(hdev_ili_probe(&t, &id) == HDEV_ERR_STATE,
              "ili: probe before power is a state error");
        CHECK(hdev_ili_power_on(&t, &mock.bus) == HDEV_OK &&
              t.state == HDEV_ILI_POWERED, "ili: power law completes");
        CHECK(hdev_ili_probe(&t, &id) == HDEV_ERR_NO_EXECUTOR,
              "ili: identity meets the protocol empty seat");
        CHECK(hdev_ili_power_off(&t) == HDEV_OK &&
              t.state == HDEV_ILI_OFF, "ili: power off");
    }

    /* --- audio -------------------------------------------------- */
    {
        hdev_audio a;
        hdev_audio_dai dai = {48000, HDEV_AUDIO_FMT_I2S, 16, 2};
        memset(&a, 0, sizeof a);
        CHECK(hdev_audio_set_bias(&a, HDEV_AUDIO_ON) == HDEV_ERR_STATE,
              "audio: OFF -> ON leap refused");
        CHECK(hdev_audio_set_dai(&a, &dai) == HDEV_OK,
              "audio: a lawful DAI is held");
        dai.rate = 12345;
        CHECK(hdev_audio_set_dai(&a, &dai) == HDEV_ERR_ARG,
              "audio: a rate outside the set is refused");
        dai.rate = 48000; dai.channels = 8;
        CHECK(hdev_audio_set_dai(&a, &dai) == HDEV_ERR_ARG,
              "audio: channels beyond the seat refused");
        dai.channels = 2;
        CHECK(hdev_audio_set_dai(&a, &dai) == HDEV_OK &&
              hdev_audio_set_bias(&a, HDEV_AUDIO_STANDBY) == HDEV_OK &&
              hdev_audio_set_bias(&a, HDEV_AUDIO_PREPARE) == HDEV_OK &&
              hdev_audio_set_bias(&a, HDEV_AUDIO_ON) == HDEV_OK,
              "audio: the bias law walks one step at a time");
        CHECK(hdev_audio_commit(&a, &mock.bus) == HDEV_ERR_NO_EXECUTOR,
              "audio: commit meets the register empty seat");
    }

    /* --- sensor hub --------------------------------------------- */
    {
        hdev_shub s;
        hdev_sensor_sample out;
        /* house frame: [type][len][x i32][y i32][z i32][ts u32] */
        uint8_t frame[18];
        memset(&s, 0, sizeof s);
        memset(frame, 0, sizeof frame);
        frame[0] = HDEV_SNS_ACCELEROMETER;
        frame[1] = 16;
        frame[2] = 0x10; frame[6] = 0x20; frame[10] = 0x30;
        frame[14] = 0x40;
        CHECK(hdev_shub_decode(&s, frame, sizeof frame, &out)
                  == HDEV_ERR_STATE,
              "shub: a silent sensor's frame is refused");
        CHECK(hdev_shub_enable(&s, HDEV_SNS_ACCELEROMETER) == HDEV_OK,
              "shub: enable accelerometer");
        CHECK(hdev_shub_decode(&s, frame, sizeof frame, &out) == HDEV_OK &&
              out.x == 0x10 && out.y == 0x20 && out.z == 0x30 &&
              out.timestamp_ms == 0x40,
              "shub: vector frame decodes field for field");
        CHECK(hdev_shub_enable(&s, HDEV_SNS__COUNT) == HDEV_ERR_ARG,
              "shub: a type beyond the vocabulary refused");
    }

    /* --- camera --------------------------------------------------- */
    {
        hdev_camera c;
        memset(&c, 0, sizeof c);
        hdev_mock_clear_transcript(&mock);
        CHECK(hdev_camera_power_on(&c, &mock.bus, HDEV_CIS_JN1)
                  == HDEV_OK && c.state == HDEV_CAM_STANDBY,
              "camera: JN1 power law lands in STANDBY");
        CHECK(txn_gpio(&mock, 0, HDEV_GPIO_POWER, 1) &&
              txn_gpio(&mock, 1, HDEV_GPIO_RESET, 0) &&
              txn_gpio(&mock, 2, HDEV_GPIO_ENABLE, 1) &&
              mock.txn[3].kind == TXN_SLEEP &&
              txn_gpio(&mock, 4, HDEV_GPIO_RESET, 1),
              "camera: transcript walks rails, reset held, clock, release");
        CHECK(hdev_camera_set_stream(&c, 4, 1200) == HDEV_OK,
              "camera: a lawful stream shape is held");
        CHECK(hdev_camera_set_stream(&c, 9, 1200) == HDEV_ERR_ARG,
              "camera: lanes beyond four refused");
        CHECK(hdev_camera_commit(&c) == HDEV_ERR_NO_EXECUTOR,
              "camera: commit meets the register empty seat");
        CHECK(hdev_camera_power_off(&c) == HDEV_OK,
              "camera: power off");
    }

    /* --- fingerprint ---------------------------------------------- */
    {
        hdev_fingerprint f;
        uint8_t tx[4] = {0x01, 0x02, 0x03, 0x04};
        uint8_t rx[4] = {0};
        int level = -1;
        memset(&f, 0, sizeof f);
        CHECK(hdev_fingerprint_xfer(&f, tx, rx, sizeof tx)
                  == HDEV_ERR_STATE,
              "fingerprint: no transfers while OFF");
        CHECK(hdev_fingerprint_power_on(&f, &mock.bus) == HDEV_OK &&
              f.state == HDEV_FP_IDLE, "fingerprint: power law completes");
        CHECK(hdev_fingerprint_xfer(&f, tx, rx, sizeof tx) == HDEV_OK,
              "fingerprint: a bounded transfer is carried");
        CHECK(hdev_fingerprint_xfer(&f, tx, rx, HDEV_FP_MAX_XFER + 1)
                  == HDEV_ERR_ARG,
              "fingerprint: an oversize transfer refused");
        mock.gpio_level[HDEV_GPIO_IRQ] = 1;
        CHECK(hdev_fingerprint_irq_level(&f, &level) == HDEV_OK &&
              level == 1, "fingerprint: the irq line reads back");
        CHECK(hdev_fingerprint_power_off(&f) == HDEV_OK,
              "fingerprint: power off");
    }

    /* --- power ------------------------------------------------------ */
    {
        hdev_power p;
        store_ctx store;
        hdev_power_backend be = {&store, store_get, store_set};
        int32_t v = 0;
        memset(&p, 0, sizeof p);
        memset(&store, 0, sizeof store);
        store.v[HDEV_PSY_CAPACITY] = 87;
        store.v[HDEV_PSY_ONLINE] = 0;
        CHECK(hdev_power_get(&p, &be, HDEV_PSY_CAPACITY, &v) == HDEV_OK &&
              v == 87, "power: a lawful answer is returned");
        store.v[HDEV_PSY_CAPACITY] = 140;
        CHECK(hdev_power_get(&p, &be, HDEV_PSY_CAPACITY, &v)
                  == HDEV_ERR_BUS,
              "power: an impossible answer is judged, not believed");
        store.v[HDEV_PSY_CAPACITY] = 87;
        CHECK(hdev_power_set(&p, &be, HDEV_PSY_INPUT_CURRENT_LIMIT,
                             1500000) == HDEV_ERR_STATE,
              "power: charge control with no source refused");
        store.v[HDEV_PSY_ONLINE] = 1;
        CHECK(hdev_power_set(&p, &be, HDEV_PSY_INPUT_CURRENT_LIMIT,
                             1500000) == HDEV_OK &&
              store.v[HDEV_PSY_INPUT_CURRENT_LIMIT] == 1500000,
              "power: a bounded control write lands");
        CHECK(hdev_power_set(&p, &be, HDEV_PSY_INPUT_CURRENT_LIMIT,
                             9000000) == HDEV_ERR_ARG,
              "power: a control write beyond bounds refused");
        CHECK(hdev_power_set(&p, &be, HDEV_PSY_CAPACITY, 50)
                  == HDEV_ERR_ARG,
              "power: a read-only property refuses writes");
        CHECK(hdev_power_get(&p, hdev_power_no_executor(),
                             HDEV_PSY_CAPACITY, &v)
                  == HDEV_ERR_NO_EXECUTOR,
              "power: the standing backend refuses honestly");
    }

    /* --- modem ------------------------------------------------------- */
    {
        hdev_modem m;
        memset(&m, 0, sizeof m);
        hdev_mock_clear_transcript(&mock);
        CHECK(hdev_modem_channel_open(&m, HDEV_CP_CH_FMT)
                  == HDEV_ERR_STATE,
              "modem: no channels before READY");
        CHECK(hdev_modem_boot(&m, &mock.bus) == HDEV_OK &&
              m.state == HDEV_CP_BOOTING, "modem: boot rings the doorbell");
        CHECK(txn_gpio(&mock, 0, HDEV_GPIO_IRQ, 1) &&
              txn_gpio(&mock, 1, HDEV_GPIO_IRQ, 0),
              "modem: the doorbell transcript is one pulse");
        CHECK(hdev_modem_cp_ready(&m) == HDEV_OK &&
              m.state == HDEV_CP_READY, "modem: CP ready");
        CHECK(hdev_modem_channel_open(&m, HDEV_CP_CH_BOOT)
                  == HDEV_ERR_ARG,
              "modem: the BOOT channel is never opened by hand");
        CHECK(hdev_modem_channel_open(&m, HDEV_CP_CH_FMT) == HDEV_OK &&
              hdev_modem_channel_open(&m, HDEV_CP_CH_RAW) == HDEV_OK,
              "modem: FMT and RAW open in READY");
        CHECK(hdev_modem_channel_open(&m, HDEV_CP_CH_FMT)
                  == HDEV_ERR_STATE,
              "modem: a second opening of an open channel refused");
        CHECK(hdev_modem_cp_crashed(&m) == HDEV_OK &&
              m.open_mask == 0,
              "modem: a crash closes every channel at once");
        CHECK(hdev_modem_channel_open(&m, HDEV_CP_CH_FMT)
                  == HDEV_ERR_STATE,
              "modem: CRASHED opens nothing");
        CHECK(hdev_modem_reset(&m) == HDEV_OK &&
              m.state == HDEV_CP_DOWN,
              "modem: CRASHED returns only through DOWN");
    }

    printf("hdev seats: %d/%d checks passed\n",
           checks - failures, checks);
    return failures ? 1 : 0;
}

/* 93 — Live, Love, and let Love, Live. */
