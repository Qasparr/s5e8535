/*
 * 93
 * hdev_bus.h — the one road every house device driver walks.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: every device module in this layer speaks to its part
 *   through this vtable and through nothing else. A module holds
 *   protocol law — init sequences, register surfaces, report
 *   decoding, state machines. The vtable holds issuance. The two
 *   are never mixed, so the protocol law can be exercised entire
 *   in the chamber against the recording mock bus, and the same
 *   source cross-compiles for AArch64 unchanged.
 * DOCTRINE: the executor is a named empty seat. A backend that
 *   issues to real buses (Linux i2c-dev / spidev / gpiochip) is
 *   REAL-lane work: it belongs to hardware verification, and no
 *   backend seated in this layer claims it. hdev_bus_no_executor()
 *   returns the standing refusal every unseated issuance meets.
 * TIER: DESIGN/SIM — protocol law validated in simulation only,
 *   per Plate III. No claim about any physical device.
 */

#ifndef HDEV_BUS_H
#define HDEV_BUS_H

#include <stddef.h>
#include <stdint.h>

/* The standing result codes of the layer. */
enum hdev_result {
    HDEV_OK = 0,
    HDEV_ERR_ARG = -1,        /* a caller broke the contract      */
    HDEV_ERR_STATE = -2,      /* the state law forbids this call  */
    HDEV_ERR_BUS = -3,        /* the bus answered with failure    */
    HDEV_ERR_IDENTITY = -4,   /* the part is not who it claims    */
    HDEV_ERR_NO_EXECUTOR = -5 /* the empty seat: no real issuance */
};

/* GPIO lines a module may name. The numbers are the module's own
 * seat assignments from its device tree node, never global truth. */
enum hdev_gpio {
    HDEV_GPIO_RESET = 0,
    HDEV_GPIO_ENABLE = 1,
    HDEV_GPIO_IRQ = 2,
    HDEV_GPIO_POWER = 3,
    HDEV_GPIO__COUNT = 4
};

typedef struct hdev_bus {
    void *ctx;
    /* I2C: write len bytes to the 7-bit address; read places reg
     * first (repeated-start register read), then len bytes. */
    int (*i2c_write)(void *ctx, uint8_t addr7,
                     const uint8_t *buf, size_t len);
    int (*i2c_read_reg)(void *ctx, uint8_t addr7, uint8_t reg,
                        uint8_t *buf, size_t len);
    /* SPI: full-duplex transfer; rx may be NULL for write-only. */
    int (*spi_xfer)(void *ctx, const uint8_t *tx, uint8_t *rx,
                    size_t len);
    /* GPIO: drive a named line; read returns its level. */
    int (*gpio_write)(void *ctx, int gpio, int value);
    int (*gpio_read)(void *ctx, int gpio, int *value);
    /* Time: the modules never sleep behind the bus's back. */
    void (*msleep)(void *ctx, unsigned ms);
    uint64_t (*now_ms)(void *ctx);
} hdev_bus;

/* The empty seat, as a bus: every issuance entry point refuses
 * with HDEV_ERR_NO_EXECUTOR; time still answers, so a module's
 * state law can be walked against it. Seated by hdev_bus.c. */
const hdev_bus *hdev_bus_no_executor(void);

#endif /* HDEV_BUS_H */

/* 93 — Live, Love, and let Love, Live. */
