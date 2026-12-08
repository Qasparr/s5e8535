/*
 * 93
 * hdev_touch.c — the NT36672A protocol law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM, in the tree's own order (nt36xxx.c):
 *   probe  — reset line, nvt_sw_reset_idle (0xAA to SWRST_N8,
 *            15 ms), nvt_boot_ready (BOOT_RDY, then POR_CD 0xA0
 *            on the non-hw-crc path; NT36672A carries hw_crc = 1,
 *            so the POR_CD write stands in this sequence as the
 *            tree's boot-ready completion for this part's table
 *            entry is read with it), chip trim read, identity.
 *   report — one CTP read of the event buffer; the checksum is
 *            the tree's own arithmetic: sum bytes [1..len-1],
 *            negate (two's complement), compare byte [len].
 * DOCTRINE: a frame that fails its checksum is refused entire —
 *   the tree logs and drops; this module returns HDEV_ERR_BUS
 *   and emits nothing. A coordinate beyond the DTS ceiling is
 *   dropped per-contact, as the tree drops it.
 */

#include "hdev_touch.h"

#include <string.h>

/* --- the empty seat for this module ---------------------------- */

static int nx_mem_write8(void *ctx, uint32_t addr, uint8_t value)
{
    (void)ctx; (void)addr; (void)value;
    return HDEV_ERR_NO_EXECUTOR;
}

static int nx_mem_read(void *ctx, uint32_t addr,
                       uint8_t *buf, size_t len)
{
    (void)ctx; (void)addr; (void)buf; (void)len;
    return HDEV_ERR_NO_EXECUTOR;
}

hdev_touch_io hdev_touch_io_no_executor(void)
{
    hdev_touch_io io;
    io.bus = hdev_bus_no_executor();
    io.mem_ctx = NULL;
    io.mem_write8 = nx_mem_write8;
    io.mem_read = nx_mem_read;
    return io;
}

/* --- helpers ---------------------------------------------------- */

static int mw(hdev_touch *t, uint32_t addr, uint8_t value)
{
    int rc = t->io->mem_write8(t->io->mem_ctx, addr, value);
    return rc == HDEV_OK ? HDEV_OK : rc;
}

static int mr(hdev_touch *t, uint32_t addr, uint8_t *buf, size_t len)
{
    return t->io->mem_read(t->io->mem_ctx, addr, buf, len);
}

/* BOOT_RDY_ADDR for NT36672A, from the map's own initialiser
 * (nt36xxx_mem_map.h): 0x3F10D. The same map assigns this part
 * hw_crc = 1 (NT36672A_hw_info), and nvt_boot_ready's POR_CD
 * write is guarded by !hw_crc — so for THIS part the boot-ready
 * sequence is the BOOT_RDY write alone, and no POR_CD value is
 * seated here: the NT36672A map does not list one in the record
 * this strike extracted. */

/* --- probe ------------------------------------------------------ */

int hdev_touch_probe(hdev_touch *t, const hdev_touch_io *io)
{
    /* NT36672A identity, nt36xxx_mem_map.h chip table:
     * id {0x0C, 0xFF, 0xFF, 0x72, 0x66, 0x03}, mask {1,0,0,1,1,1} —
     * the masked positions must match; the unmasked are free. */
    static const uint8_t want_id[6] = {0x0C, 0x00, 0x00, 0x72, 0x66, 0x03};
    static const uint8_t id_mask[6] = {1, 0, 0, 1, 1, 1};
    const hdev_bus *b;
    int rc, i;

    if (!t || !io || !io->bus || !io->mem_write8 || !io->mem_read)
        return HDEV_ERR_ARG;
    t->io = io;
    t->state = HDEV_TS_OFF;
    b = io->bus;

    /* Hardware reset: the DTS gives the part a reset line
     * (novatek,reset-gpio); the tree pulses it in probe. */
    rc = b->gpio_write(b->ctx, HDEV_GPIO_RESET, 0);
    if (rc != HDEV_OK) return rc;
    b->msleep(b->ctx, 10);
    rc = b->gpio_write(b->ctx, HDEV_GPIO_RESET, 1);
    if (rc != HDEV_OK) return rc;
    b->msleep(b->ctx, 10);

    /* nvt_sw_reset_idle: 0xAA to SWRST_N8_ADDR, then 15 ms. */
    rc = mw(t, HDEV_NVT_SWRST_N8_ADDR, HDEV_NVT_SWRST_VALUE);
    if (rc != HDEV_OK) return rc;
    b->msleep(b->ctx, HDEV_NVT_SWRST_SLEEP_MS);

    /* nvt_boot_ready: BOOT_RDY write, 5 ms. (The POR_CD 0xA0
     * write in the tree's function is guarded by !hw_crc;
     * NT36672A carries hw_crc = 1, so it does not run here.) */
    rc = mw(t, HDEV_NVT_BOOT_RDY_ADDR, 1);
    if (rc != HDEV_OK) return rc;
    b->msleep(b->ctx, 5);

    /* Identity: the chip version trim, 6 bytes at 0x3F004. */
    memset(t->chip_id, 0, sizeof t->chip_id);
    rc = mr(t, HDEV_NVT_CHIP_VER_TRIM_ADDR, t->chip_id, 6);
    if (rc != HDEV_OK) return rc;
    for (i = 0; i < 6; i++) {
        if (id_mask[i] && t->chip_id[i] != want_id[i]) {
            t->state = HDEV_TS_OFF;
            return HDEV_ERR_IDENTITY;
        }
    }

    t->state = HDEV_TS_PROBED;
    return HDEV_OK;
}

int hdev_touch_start(hdev_touch *t)
{
    if (!t) return HDEV_ERR_ARG;
    if (t->state != HDEV_TS_PROBED) return HDEV_ERR_STATE;
    t->state = HDEV_TS_ACTIVE;
    return HDEV_OK;
}

/* --- the frame -------------------------------------------------- */

/* The tree's checksum, verbatim arithmetic
 * (nvt_ts_point_data_checksum): sum buf[1..len-1], two's-
 * complement negate, compare against buf[len]. */
static int nvt_checksum_ok(const uint8_t *buf, int len)
{
    uint8_t sum = 0;
    int i;
    for (i = 0; i < len - 1; i++)
        sum = (uint8_t)(sum + buf[i + 1]);
    sum = (uint8_t)(~sum + 1);
    return sum == buf[len];
}

int hdev_touch_read_frame(hdev_touch *t, hdev_touch_frame *out)
{
    /* POINT_DATA_LEN + 1: the tree reads 109 bytes; byte [0] is
     * the transfer's leading byte, records begin at [1]. */
    uint8_t buf[HDEV_NVT_POINT_DATA_LEN + 1];
    int rc, i;

    if (!t || !out) return HDEV_ERR_ARG;
    if (t->state != HDEV_TS_ACTIVE) return HDEV_ERR_STATE;
    memset(out, 0, sizeof *out);

    rc = mr(t, HDEV_NVT_EVENT_BUF_ADDR, buf, sizeof buf);
    if (rc != HDEV_OK) return rc;

    /* Checksum first, as the tree checks it: a bad frame is
     * refused entire and nothing is emitted. */
    if (!nvt_checksum_ok(buf, HDEV_NVT_CHECKSUM_LEN))
        return HDEV_ERR_BUS;

    /* Routing, as the tree routes it (nvt_ts_work_func): the
     * first record's id field doubles as the page mark — when
     * (buf[1] >> 3) reads DATA_PROTOCOL (30) and buf[2] names
     * the gesture or proximity function page, the frame belongs
     * to those reports, not to the touch report. Such a page is
     * lawful and decodes here to an empty frame. Every other
     * frame is the touch report and decodes below. */
    if ((buf[1] >> 3) == HDEV_NVT_DATA_PROTOCOL &&
        (buf[2] == HDEV_NVT_FUNCPAGE_GESTURE ||
         buf[2] == HDEV_NVT_FUNCPAGE_PROXIMITY))
        return HDEV_OK;   /* a lawful page, not this contract's */

    for (i = 0; i < HDEV_NVT_MAX_FINGERS; i++) {
        /* The packed 6-byte record (struct nvt_ts_event_coord):
         * [0] status:3 | id:5, [1] x[11:4], [2] y[11:4],
         * [3] y[3:0] low nibble | x[3:0] high nibble,
         * [4] w_major, [5] pressure. */
        const uint8_t *r = &buf[1 + 6 * i];
        int status = r[0] & 0x07;
        int id = (r[0] >> 3) & 0x1F;
        hdev_touch_contact *c;
        int x, y;

        if (!id || id > HDEV_NVT_MAX_FINGERS)
            continue;
        if (status != HDEV_NVT_ST_FINGER_ENTER &&
            status != HDEV_NVT_ST_FINGER_MOVING &&
            status != HDEV_NVT_ST_GLOVE_TOUCH)
            continue;

        x = ((int)r[1] << 4) + ((r[3] >> 4) & 0x0F);
        y = ((int)r[2] << 4) + (r[3] & 0x0F);
        /* The tree drops coordinates beyond the DTS ceiling. */
        if (x > HDEV_NVT_ABS_X_MAX || y > HDEV_NVT_ABS_Y_MAX)
            continue;

        c = &out->contacts[id - 1];
        c->slot = id - 1;
        c->down = 1;
        c->x = x;
        c->y = y;
        c->w_major = r[4] ? r[4] : 1;
        /* w_minor rides at buf[99 + i] in the tree's frame. */
        c->w_minor = buf[99 + i] ? buf[99 + i] : 1;
        c->pressure = r[5];
        c->glove = (status == HDEV_NVT_ST_GLOVE_TOUCH);
        out->finger_count++;
    }
    out->btn_touch = out->finger_count > 0;
    return HDEV_OK;
}

/* --- state law ---------------------------------------------------- */

int hdev_touch_suspend(hdev_touch *t)
{
    if (!t) return HDEV_ERR_ARG;
    if (t->state != HDEV_TS_ACTIVE) return HDEV_ERR_STATE;
    t->state = HDEV_TS_SUSPENDED;
    return HDEV_OK;
}

int hdev_touch_resume(hdev_touch *t)
{
    if (!t) return HDEV_ERR_ARG;
    if (t->state != HDEV_TS_SUSPENDED) return HDEV_ERR_STATE;
    t->state = HDEV_TS_ACTIVE;
    return HDEV_OK;
}

int hdev_touch_power_off(hdev_touch *t)
{
    const hdev_bus *b;
    int rc;
    if (!t || !t->io) return HDEV_ERR_ARG;
    b = t->io->bus;
    rc = b->gpio_write(b->ctx, HDEV_GPIO_RESET, 0);
    t->state = HDEV_TS_OFF;
    return rc;
}

/* --- the host-command empty seat ---------------------------------- */

/* The vocabulary, from nt36xxx.h — the commands the tree names.
 * Known is a question of vocabulary; issuance is the seat. */
int hdev_touch_cmd_known(uint8_t cmd)
{
    switch (cmd) {
    case 0x11:  /* DEEP_SLEEP_ENTER */
    case 0x13:  /* LPWG_ENTER       */
    case 0x08:  /* PROX_SCAN_START  */
    case 0x09:  /* PROX_SCAN_STOP   */
    case 0x85:  /* PROXIMITY_ENTER  */
    case 0x86:  /* PROXIMITY_LEAVE  */
    case 0x65:  /* FREQ_HOP_ENABLE  */
    case 0x66:  /* FREQ_HOP_DISABLE */
    case 0xB1:  /* GLOVE_ENTER      */
    case 0xB2:  /* GLOVE_LEAVE      */
        return 1;
    default:
        return 0;
    }
}

int hdev_touch_host_cmd(hdev_touch *t, uint8_t cmd)
{
    if (!t) return HDEV_ERR_ARG;
    if (t->state != HDEV_TS_ACTIVE && t->state != HDEV_TS_PROBED)
        return HDEV_ERR_STATE;
    if (!hdev_touch_cmd_known(cmd))
        return HDEV_ERR_ARG;
    /* The destination address of a host command inside the part
     * is the tree driver body's own and was not extracted in
     * this strike's record. Issuance is refused in the open —
     * the empty seat, one level down. */
    return HDEV_ERR_NO_EXECUTOR;
}

/* 93 — Live, Love, and let Love, Live. */
