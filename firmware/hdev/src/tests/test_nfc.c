/*
 * 93
 * test_nfc.c — the PN547 battery.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: the mock bus records every transaction; the
 *   battery judges the download posture's transcript against
 *   the sequence extracted from the tree's pn547.c (VEN high,
 *   FIRM high, 5 ms, VEN low, 5 ms, VEN high), the transport's
 *   self-judging frames, and the header-led read.
 */

#include "hdev_nfc.h"
#include "hdev_mock.h"

#include <stdio.h>
#include <string.h>

static int checks, failures;
#define CHECK(cond, name) do { \
    checks++; \
    if (cond) { printf("  ok %2d  %s\n", checks, name); } \
    else { failures++; printf("  FAIL %2d  %s\n", checks, name); } \
} while (0)

/* Is transcript entry i a GPIO write of (line, value)? */
static int txn_gpio(const hdev_mock *m, size_t i, int line, int val)
{
    return i < m->txn_count && m->txn[i].kind == TXN_GPIO_WRITE &&
           m->txn[i].addr == (uint8_t)line &&
           m->txn[i].bytes[0] == (uint8_t)val;
}

int main(void)
{
    hdev_mock mock;
    hdev_nfc n;
    static const uint8_t nci_init[] = {0x20, 0x01, 0x02, 0x00, 0x00};
    static const uint8_t bad_len[] = {0x20, 0x01, 0x05, 0x00};
    uint8_t buf[64];
    size_t out_len = 0;

    printf("hdev_nfc battery — PN547 seat\n");
    hdev_mock_init(&mock);
    memset(&n, 0, sizeof n);

    CHECK(hdev_nfc_write_frame(&n, nci_init, sizeof nci_init)
              == HDEV_ERR_STATE,
          "law: no frames while OFF");

    CHECK(hdev_nfc_set_power(&n, &mock.bus, HDEV_NFC_FW_DOWNLOAD)
              == HDEV_OK,
          "download: sequence completes");
    CHECK(n.state == HDEV_NFC_ST_DOWNLOAD,
          "download: lands in download posture");
    /* The extracted head, in order: VEN 1, FIRM 1, sleep,
     * VEN 0, sleep, then the completion VEN 1. */
    CHECK(txn_gpio(&mock, 0, HDEV_GPIO_ENABLE, 1) &&
          txn_gpio(&mock, 1, HDEV_GPIO_POWER, 1) &&
          mock.txn[2].kind == TXN_SLEEP &&
          txn_gpio(&mock, 3, HDEV_GPIO_ENABLE, 0) &&
          mock.txn[4].kind == TXN_SLEEP &&
          txn_gpio(&mock, 5, HDEV_GPIO_ENABLE, 1),
          "download: transcript matches the tree's sequence");

    CHECK(hdev_nfc_set_power(&n, &mock.bus, HDEV_NFC_ON) == HDEV_OK &&
          n.state == HDEV_NFC_ST_ON, "on: VEN raised, state ON");
    CHECK(hdev_nfc_write_frame(&n, bad_len, sizeof bad_len)
              == HDEV_ERR_ARG,
          "transport: a frame that disagrees with itself is refused");
    CHECK(hdev_nfc_write_frame(&n, nci_init, sizeof nci_init)
              == HDEV_OK,
          "transport: a lawful NCI frame is carried");
    CHECK(mock.txn[mock.txn_count - 1].kind == TXN_I2C_WRITE &&
          mock.txn[mock.txn_count - 1].addr == HDEV_PN547_I2C_ADDR,
          "transport: the frame went to 0x2B");

    /* Seed a CORE_RESET_NTF at the frame window and read it. */
    {
        static const uint8_t ntf[] = {0x60, 0x00, 0x03,
                                      0x02, 0x01, 0x01};
        hdev_mock_seed(&mock, HDEV_PN547_I2C_ADDR, 0, ntf, sizeof ntf);
        CHECK(hdev_nfc_read_frame(&n, buf, sizeof buf, &out_len)
                  == HDEV_OK && out_len == sizeof ntf &&
              memcmp(buf, ntf, sizeof ntf) == 0,
              "read: header-led read returns the whole frame");
        CHECK(hdev_nfc_is_core_reset_ntf(buf, out_len) == 1,
              "read: CORE_RESET_NTF recognised at the head");
    }

    CHECK(hdev_nfc_set_power(&n, &mock.bus, HDEV_NFC_OFF) == HDEV_OK &&
          n.state == HDEV_NFC_ST_OFF, "off: VEN and FIRM dropped");

    printf("hdev_nfc: %d/%d checks passed\n",
           checks - failures, checks);
    return failures ? 1 : 0;
}

/* 93 — Live, Love, and let Love, Live. */
