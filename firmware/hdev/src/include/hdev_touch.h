/*
 * 93
 * hdev_touch.h — the house touchscreen contract, NT36672A seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE PART, as the tree documents it (android_kernel_samsung_
 * s5e8535, in-chamber inventory of 2026-12-07):
 *   - Novatek NT36672A TDDI, SPI chip-select 0 at 9.6 MHz
 *     (a14x DTS node novatek@0, compatible "nvt_ts_spi",
 *     spi-max-frequency <0x927c00>), firmware seat
 *     nt36672_a14x_tianma.bin (Tianma panel).
 *   - novatek,resolution = <0x438 0x968> = 1080 x 2408 — the
 *     absolute-coordinate ceiling the tree's own report validates
 *     against.
 *   - The tree's driver seat: drivers/input/touchscreen/novatek/
 *     nt36523_spi (nt36xxx.c / nt36xxx.h / nt36xxx_mem_map.h).
 *     Every protocol constant in this header is taken from that
 *     seat or from the DTS node; each names its source inline.
 * MECHANISM: this module holds the protocol law — reset and
 *   boot-ready sequencing, chip identity, the event-buffer read
 *   and its checksum, the point-record decode, and the evdev
 *   output contract. Issuance rides the hdev_bus vtable plus a
 *   memory window (the part is memory-mapped over SPI: the tree's
 *   nvt_write_addr / nvt_read_addr contract is (address, value)).
 * DOCTRINE — the named sub-seat: the byte framing of the address
 *   phase inside nvt_write_addr is the tree driver body's own and
 *   was NOT extracted in this strike's record. This module
 *   programs the contract (address + value through the window);
 *   the window's byte framing is a REAL-lane verification item,
 *   and the no-executor window refuses it like every other
 *   unseated issuance. Nothing here claims a byte reached a part.
 * TIER: DESIGN/SIM — protocol law validated in simulation only,
 *   per Plate III.
 */

#ifndef HDEV_TOUCH_H
#define HDEV_TOUCH_H

#include "hdev_bus.h"

/* --- the tree's constants, each with its coordinate ------------ */

/* DTS novatek@0 (a14x_eur_open_w00_r04.dts) */
#define HDEV_NVT_SPI_MAX_HZ      9600000u   /* <0x927c00>        */
#define HDEV_NVT_ABS_X_MAX       1080       /* resolution <0x438> */
#define HDEV_NVT_ABS_Y_MAX       2408       /* resolution <0x968> */
#define HDEV_NVT_SWRST_N8_ADDR   0x3F0FEu   /* novatek,swrst-n8-addr */
#define HDEV_NVT_SPI_RD_FAST_ADDR 0x3F310u  /* novatek,spi-rd-fast-addr */

/* nt36xxx_mem_map.h — NT36672A_memory_map */
#define HDEV_NVT_EVENT_BUF_ADDR  0x21C00u
/* nt36xxx_mem_map.h — CHIP_VER_TRIM_ADDR */
#define HDEV_NVT_CHIP_VER_TRIM_ADDR 0x3F004u
/* nt36xxx.h */
#define HDEV_NVT_MAX_FINGERS     10         /* TOUCH_MAX_FINGER_NUM */
#define HDEV_NVT_FORCE_MAX       1000       /* TOUCH_FORCE_NUM      */
#define HDEV_NVT_POINT_DATA_LEN  108        /* nt36xxx.c POINT_DATA_LEN */
#define HDEV_NVT_CHECKSUM_LEN    65         /* POINT_DATA_CHECKSUM_LEN */
/* nt36xxx.c — nvt_sw_reset_idle: write 0xAA, then sleep 15 ms */
#define HDEV_NVT_SWRST_VALUE     0xAA
#define HDEV_NVT_SWRST_SLEEP_MS  15
/* nt36xxx_mem_map.h — NT36672A BOOT_RDY_ADDR. The map's POR_CD
 * write in nvt_boot_ready is guarded by !hw_crc and this part
 * carries hw_crc = 1, so no POR_CD value is seated for it. */
#define HDEV_NVT_BOOT_RDY_ADDR   0x3F10Du
/* nt36xxx.c — report routing: (point_data[1] >> 3) == 30 names a
 * data page; point_data[2] is the function page */
#define HDEV_NVT_DATA_PROTOCOL   30
#define HDEV_NVT_FUNCPAGE_GESTURE   0x01
#define HDEV_NVT_FUNCPAGE_PROXIMITY 0x02
/* nt36xxx.c — point record status values */
#define HDEV_NVT_ST_FINGER_ENTER  0x01
#define HDEV_NVT_ST_FINGER_MOVING 0x02
#define HDEV_NVT_ST_GLOVE_TOUCH   0x06

/* The memory window: the (address, value) contract of the tree's
 * nvt_write_addr / nvt_read_addr, as an issuance surface. */
typedef struct hdev_touch_io {
    const hdev_bus *bus;
    void *mem_ctx;
    int (*mem_write8)(void *mem_ctx, uint32_t addr, uint8_t value);
    int (*mem_read)(void *mem_ctx, uint32_t addr,
                    uint8_t *buf, size_t len);
} hdev_touch_io;

/* The empty seat for this module: bus and window both refuse. */
hdev_touch_io hdev_touch_io_no_executor(void);

enum hdev_touch_state {
    HDEV_TS_OFF = 0,
    HDEV_TS_PROBED,      /* identity struck and matched          */
    HDEV_TS_ACTIVE,      /* event reads lawful                   */
    HDEV_TS_SUSPENDED
};

/* One decoded contact, in the evdev output contract's terms:
 * the tree's own report (nvt_ts_touch_report) emits, per slot,
 * ABS_MT_POSITION_X/Y, ABS_MT_TOUCH_MAJOR, ABS_MT_TOUCH_MINOR,
 * the slot state, and BTN_TOUCH over the frame. This struct is
 * that frame, one contact of it. */
typedef struct {
    int slot;            /* 0..HDEV_NVT_MAX_FINGERS-1            */
    int down;            /* slot state: contact present          */
    int x, y;            /* validated against the DTS ceiling    */
    int w_major;         /* ABS_MT_TOUCH_MAJOR (0 reads as 1)    */
    int w_minor;         /* ABS_MT_TOUCH_MINOR (0 reads as 1)    */
    int pressure;        /* record pressure byte, 0..255         */
    int glove;           /* status was GLOVE_TOUCH               */
} hdev_touch_contact;

/* A decoded frame: the contacts plus the frame's own verdicts. */
typedef struct {
    hdev_touch_contact contacts[HDEV_NVT_MAX_FINGERS];
    int finger_count;
    int btn_touch;       /* BTN_TOUCH over the frame             */
} hdev_touch_frame;

typedef struct {
    const hdev_touch_io *io;
    enum hdev_touch_state state;
    uint8_t chip_id[6];  /* the struck identity, for the record  */
} hdev_touch;

/* Power + reset + identity. Lawful from OFF; lands in PROBED.
 * The sequence is the tree's: hardware reset line, software
 * reset (0xAA to SWRST_N8, 15 ms), boot-ready, then the chip
 * version trim read and the NT36672A identity match
 * (nt36xxx_mem_map.h chip table: id {0x0C, -, -, 0x72, 0x66, 0x03},
 * mask {1, 0, 0, 1, 1, 1}). A part that answers otherwise is
 * HDEV_ERR_IDENTITY, and the module stays OFF. */
int hdev_touch_probe(hdev_touch *t, const hdev_touch_io *io);

/* PROBED -> ACTIVE. No issuance beyond the state change: the
 * tree enables the interrupt and the reports flow. */
int hdev_touch_start(hdev_touch *t);

/* Read and decode one event frame. ACTIVE only. The read is the
 * tree's: POINT_DATA_LEN + 1 bytes from the event buffer, the
 * two's-complement checksum over bytes [1..64] against byte [65],
 * the protocol and function-page routing, then the 6-byte packed
 * records (status:3 | id:5, x[11:4], y[11:4], y[3:0]|x[3:0],
 * w_major, pressure). Coordinates beyond the DTS ceiling are
 * dropped, as the tree drops them. */
int hdev_touch_read_frame(hdev_touch *t, hdev_touch_frame *out);

/* ACTIVE -> SUSPENDED / SUSPENDED -> ACTIVE / any -> OFF. */
int hdev_touch_suspend(hdev_touch *t);
int hdev_touch_resume(hdev_touch *t);
int hdev_touch_power_off(hdev_touch *t);

/* The host-command vocabulary the tree defines (nt36xxx.h):
 * DEEP_SLEEP_ENTER 0x11, LPWG_ENTER 0x13, and their kin. The
 * command's destination address inside the part is the tree
 * driver body's own and was not extracted in this strike's
 * record: issuance is a named empty seat — this function
 * validates the vocabulary and refuses, in the open. */
int hdev_touch_host_cmd(hdev_touch *t, uint8_t cmd);
int hdev_touch_cmd_known(uint8_t cmd);

#endif /* HDEV_TOUCH_H */

/* 93 — Live, Love, and let Love, Live. */
