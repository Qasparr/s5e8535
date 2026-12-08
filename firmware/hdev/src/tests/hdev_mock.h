/*
 * 93
 * hdev_mock.h — the recording bus the batteries judge against.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: the mock implements the hdev_bus vtable over a
 *   scripted part: reads answer from a register file the test
 *   seeds (address -> byte window), writes land in the same file,
 *   and EVERY transaction is appended to a transcript the battery
 *   then compares, byte for byte, against the sequence the tree
 *   documents for the part. A module that issues one byte out of
 *   order fails its battery in the chamber, before any hardware
 *   ever hears of it.
 * DOCTRINE: the mock is a witness, not a part. It never smooths:
 *   a read of an unseeded register answers zeroes and the
 *   transcript shows the read happened.
 */

#ifndef HDEV_MOCK_H
#define HDEV_MOCK_H

#include "hdev_bus.h"

#define HDEV_MOCK_MAX_TXN 512
#define HDEV_MOCK_MAX_BYTES 264
#define HDEV_MOCK_REGFILE 65536

enum hdev_txn_kind {
    TXN_I2C_WRITE = 1,
    TXN_I2C_READ = 2,
    TXN_SPI = 3,
    TXN_GPIO_WRITE = 4,
    TXN_GPIO_READ = 5,
    TXN_SLEEP = 6
};

typedef struct {
    int kind;
    uint8_t addr;      /* i2c address, or gpio line for GPIO kinds */
    uint8_t reg;       /* first byte / register, where one exists  */
    size_t len;
    uint8_t bytes[HDEV_MOCK_MAX_BYTES];
} hdev_txn;

typedef struct {
    hdev_bus bus;                 /* the vtable handed to modules  */
    uint8_t regs[HDEV_MOCK_REGFILE]; /* addr<<8|reg addressed file  */
    hdev_txn txn[HDEV_MOCK_MAX_TXN];
    size_t txn_count;
    int txn_overflow;
    int gpio_level[HDEV_GPIO__COUNT];
    uint64_t clock_ms;
    int fail_next;                /* arm: next issuance returns -1   */
} hdev_mock;

void hdev_mock_init(hdev_mock *m);
/* Seed a register window: bytes land at (addr<<8)|reg onward. */
void hdev_mock_seed(hdev_mock *m, uint8_t addr, uint8_t reg,
                    const uint8_t *bytes, size_t len);
/* Read back what a write left in the register file. */
uint8_t hdev_mock_reg(const hdev_mock *m, uint8_t addr, uint8_t reg);
void hdev_mock_clear_transcript(hdev_mock *m);

#endif /* HDEV_MOCK_H */

/* 93 — Live, Love, and let Love, Live. */
