/*
 * 93
 * test_touch.c — the NT36672A battery.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: the part is a mock memory of 0x40000 bytes behind
 *   the module's window, seeded with the NT36672A identity at the
 *   chip trim address and with hand-built event frames at the
 *   event buffer. The battery judges: the probe sequence's
 *   writes (software reset 0xAA to 0x3F0FE, boot-ready to
 *   0x3F10D), identity match and mismatch, the checksum's exact
 *   arithmetic (a frame whose byte [65] is corrupted is refused
 *   entire), the record decode (a two-finger frame lands on the
 *   evdev contract with the tree's own field arithmetic), the
 *   DTS-ceiling drop, the function-page routing, and the state
 *   law. Every check prints; the count is the verdict.
 */

#include "hdev_touch.h"
#include "hdev_mock.h"

#include <stdio.h>
#include <string.h>

static uint8_t part_mem[0x40000];
static int checks, failures;

#define CHECK(cond, name) do { \
    checks++; \
    if (cond) { printf("  ok %2d  %s\n", checks, name); } \
    else { failures++; printf("  FAIL %2d  %s\n", checks, name); } \
} while (0)

static int mem_write8(void *ctx, uint32_t addr, uint8_t value)
{
    (void)ctx;
    if (addr >= sizeof part_mem) return HDEV_ERR_ARG;
    part_mem[addr] = value;
    return HDEV_OK;
}

static int mem_read(void *ctx, uint32_t addr, uint8_t *buf, size_t len)
{
    (void)ctx;
    if (addr + len > sizeof part_mem) return HDEV_ERR_ARG;
    memcpy(buf, &part_mem[addr], len);
    return HDEV_OK;
}

static hdev_touch_io mock_io(hdev_mock *m)
{
    hdev_touch_io io;
    io.bus = &m->bus;
    io.mem_ctx = NULL;
    io.mem_write8 = mem_write8;
    io.mem_read = mem_read;
    return io;
}

/* Build a lawful event frame in the mock part: two contacts —
 * slot 0 at (500, 1200) w_major 12 pressure 90, slot 2 (id 3)
 * at (1079, 2407) — then seal it with the tree's checksum. */
static void seed_frame_two_fingers(void)
{
    uint8_t *b = &part_mem[HDEV_NVT_EVENT_BUF_ADDR];
    uint8_t sum = 0;
    int i;
    memset(b, 0, HDEV_NVT_POINT_DATA_LEN + 1);
    /* record for id 1 at [1]: status ENTER(1) | id 1 — its id
     * field (1) is not the DATA_PROTOCOL page mark (30), so the
     * frame routes to the touch report, as the tree routes it */
    b[1 + 0] = (1 << 3) | HDEV_NVT_ST_FINGER_ENTER;
    b[1 + 1] = (500 >> 4) & 0xFF;      /* x[11:4] */
    b[1 + 2] = (1200 >> 4) & 0xFF;     /* y[11:4] */
    b[1 + 3] = ((500 & 0xF) << 4) | (1200 & 0xF);
    b[1 + 4] = 12;                     /* w_major */
    b[1 + 5] = 90;                     /* pressure */
    /* record for id 3 at [1 + 12]: status MOVING(2) | id 3 */
    b[1 + 12] = (3 << 3) | HDEV_NVT_ST_FINGER_MOVING;
    b[1 + 13] = (1079 >> 4) & 0xFF;
    b[1 + 14] = (2407 >> 4) & 0xFF;
    b[1 + 15] = ((1079 & 0xF) << 4) | (2407 & 0xF);
    b[1 + 16] = 7;
    b[1 + 17] = 40;
    b[99 + 0] = 3;                     /* w_minor slot 0 */
    b[99 + 2] = 2;                     /* w_minor slot 2 */
    for (i = 0; i < HDEV_NVT_CHECKSUM_LEN - 1; i++)
        sum = (uint8_t)(sum + b[i + 1]);
    b[HDEV_NVT_CHECKSUM_LEN] = (uint8_t)(~sum + 1);
}

int main(void)
{
    hdev_mock mock;
    hdev_touch_io io;
    hdev_touch t;
    hdev_touch_frame f;
    static const uint8_t good_id[6] = {0x0C, 0x00, 0x00, 0x72, 0x66, 0x03};

    printf("hdev_touch battery — NT36672A seat\n");
    hdev_mock_init(&mock);
    io = mock_io(&mock);

    /* identity: the part answers as an NT36672A */
    memcpy(&part_mem[HDEV_NVT_CHIP_VER_TRIM_ADDR], good_id, 6);

    CHECK(hdev_touch_probe(&t, &io) == HDEV_OK,
          "probe: sequence completes against a true part");
    CHECK(part_mem[HDEV_NVT_SWRST_N8_ADDR] == 0xAA,
          "probe: software reset wrote 0xAA to SWRST_N8 (0x3F0FE)");
    CHECK(part_mem[HDEV_NVT_BOOT_RDY_ADDR] == 1,
          "probe: boot-ready written to BOOT_RDY (0x3F10D)");
    CHECK(t.state == HDEV_TS_PROBED, "probe: lands in PROBED");
    CHECK(hdev_touch_read_frame(&t, &f) == HDEV_ERR_STATE,
          "law: frame read refused before start");
    CHECK(hdev_touch_start(&t) == HDEV_OK, "start: PROBED -> ACTIVE");

    seed_frame_two_fingers();
    CHECK(hdev_touch_read_frame(&t, &f) == HDEV_OK,
          "frame: lawful frame decodes");
    CHECK(f.finger_count == 2, "frame: two contacts");
    CHECK(f.contacts[0].down && f.contacts[0].x == 500 &&
          f.contacts[0].y == 1200 && f.contacts[0].w_major == 12 &&
          f.contacts[0].w_minor == 3 && f.contacts[0].pressure == 90,
          "frame: slot 0 fields strike true");
    CHECK(f.contacts[2].down && f.contacts[2].x == 1079 &&
          f.contacts[2].y == 2407 && f.contacts[2].w_minor == 2,
          "frame: slot 2 at the DTS ceiling edge stands");
    CHECK(f.btn_touch == 1, "frame: BTN_TOUCH raised");

    /* checksum: corrupt one payload byte, frame must be refused */
    part_mem[HDEV_NVT_EVENT_BUF_ADDR + 10] ^= 0xFF;
    CHECK(hdev_touch_read_frame(&t, &f) == HDEV_ERR_BUS,
          "checksum: corrupted frame refused entire");
    part_mem[HDEV_NVT_EVENT_BUF_ADDR + 10] ^= 0xFF;

    /* ceiling: push slot 0 beyond 1080 — the tree drops it */
    {
        uint8_t *b = &part_mem[HDEV_NVT_EVENT_BUF_ADDR];
        uint8_t sum = 0;
        int i;
        b[1 + 1] = (2000 >> 4) & 0xFF;
        b[1 + 3] = ((2000 & 0xF) << 4) | (1200 & 0xF);
        for (i = 0; i < HDEV_NVT_CHECKSUM_LEN - 1; i++)
            sum = (uint8_t)(sum + b[i + 1]);
        b[HDEV_NVT_CHECKSUM_LEN] = (uint8_t)(~sum + 1);
        CHECK(hdev_touch_read_frame(&t, &f) == HDEV_OK &&
              f.finger_count == 1 && f.contacts[2].down,
              "ceiling: out-of-range contact dropped, other stands");
    }

    /* host commands: vocabulary judged, issuance refused */
    CHECK(hdev_touch_host_cmd(&t, 0x11) == HDEV_ERR_NO_EXECUTOR,
          "host cmd: known command meets the empty seat");
    CHECK(hdev_touch_host_cmd(&t, 0x7E) == HDEV_ERR_ARG,
          "host cmd: foreign command refused as argument");

    /* state law round trip */
    CHECK(hdev_touch_suspend(&t) == HDEV_OK, "suspend: ACTIVE -> SUSPENDED");
    CHECK(hdev_touch_read_frame(&t, &f) == HDEV_ERR_STATE,
          "law: no frames while suspended");
    CHECK(hdev_touch_resume(&t) == HDEV_OK, "resume: SUSPENDED -> ACTIVE");
    CHECK(hdev_touch_power_off(&t) == HDEV_OK &&
          t.state == HDEV_TS_OFF, "power off: lands in OFF");

    /* identity mismatch: a part that answers otherwise is refused */
    part_mem[HDEV_NVT_CHIP_VER_TRIM_ADDR + 3] = 0x99;
    CHECK(hdev_touch_probe(&t, &io) == HDEV_ERR_IDENTITY &&
          t.state == HDEV_TS_OFF,
          "identity: a foreign part is refused, module stays OFF");
    part_mem[HDEV_NVT_CHIP_VER_TRIM_ADDR + 3] = 0x72;

    /* the empty seat: probe against no executor fails honestly */
    {
        hdev_touch_io nx = hdev_touch_io_no_executor();
        CHECK(hdev_touch_probe(&t, &nx) == HDEV_ERR_NO_EXECUTOR,
              "empty seat: probe refuses without an executor");
    }

    printf("hdev_touch: %d/%d checks passed\n",
           checks - failures, checks);
    return failures ? 1 : 0;
}

/* 93 — Live, Love, and let Love, Live. */
