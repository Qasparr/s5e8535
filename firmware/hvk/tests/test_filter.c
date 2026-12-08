/*
 * 93
 * test_filter.c — the HAL Telemetry Filter's battery. Every row
 * of the verdict table in hal_telemetry_filter.c is exercised;
 * the battery fails loudly (nonzero exit, named case) rather than
 * approximately.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Anno V:xii e.n. — Method of Science, Aim of Religion.
 */

#include "hal_telemetry_filter.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;
static int checks = 0;

#define CHECK(cond, name) do { \
    checks++; \
    if (!(cond)) { failures++; \
        printf("FAIL: %s (line %d)\n", name, __LINE__); } \
} while (0)

static hvk_tlm_event ev(uint32_t classes, int dest,
                        const uint8_t *pl, size_t len)
{
    hvk_tlm_event e;
    e.classes = classes;
    e.origin = "test";
    e.payload = pl;
    e.payload_len = len;
    e.destination = dest;
    return e;
}

int main(void)
{
    hvk_filter f;
    uint8_t payload[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    uint8_t scrub[64];
    size_t scrub_len = 0;
    hvk_tlm_event e;

    hvk_filter_init(&f);
    CHECK(f.consent_opt_in == 0, "consent starts revoked");

    /* Operational-only passes locally, even with no consent. */
    e = ev(HVK_TLM_OPERATIONAL, HVK_DEST_LOCAL, payload, sizeof payload);
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_PASS_LOCAL, "operational passes local");

    /* PII without consent drops — to any destination. */
    e = ev(HVK_TLM_PII, HVK_DEST_TWIN_SYNERGY, payload, sizeof payload);
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_DROP, "PII no-consent drops at gateway");
    e = ev(HVK_TLM_LOCATION, HVK_DEST_OTHER, payload, sizeof payload);
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_DROP, "location no-consent drops elsewhere");

    /* Consent does not license other destinations. */
    hvk_filter_set_consent(&f, 1);
    e = ev(HVK_TLM_USAGE, HVK_DEST_OTHER, payload, sizeof payload);
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_DROP, "usage consented still drops off-gateway");
    e = ev(HVK_TLM_USAGE, HVK_DEST_LOCAL, payload, sizeof payload);
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_DROP, "usage consented drops local");

    /* Consent + gateway relays — scrubbed, original untouched. */
    e = ev(HVK_TLM_PII | HVK_TLM_LOCATION, HVK_DEST_TWIN_SYNERGY,
           payload, sizeof payload);
    scrub_len = 0;
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_RELAY, "PII+location consented relays at gateway");
    CHECK(scrub_len > 0, "scrub produced a record");
    CHECK(memcmp(scrub, "HVK-SCRUBBED class=0x03", 23) == 0,
          "scrub record names the classes, nothing else");
    CHECK(payload[0] == 1 && payload[7] == 8,
          "original payload unmutated by scrub");

    /* Revocation is immediate. */
    hvk_filter_set_consent(&f, 0);
    e = ev(HVK_TLM_PII, HVK_DEST_TWIN_SYNERGY, payload, sizeof payload);
    CHECK(hvk_filter_adjudicate(&f, &e, scrub, sizeof scrub, &scrub_len)
          == HVK_DROP, "revoked consent drops again at once");

    /* Counters are the audit trail: 7 seen, 5 dropped... recount:
     * seen: op, pii, loc, usage-other, usage-local, relay, revoked = 7
     * dropped: pii, loc, usage-other, usage-local, revoked = 5
     * passed_local 1, relayed 1. */
    CHECK(f.seen == 7, "counter: seen");
    CHECK(f.dropped == 5, "counter: dropped");
    CHECK(f.passed_local == 1, "counter: passed_local");
    CHECK(f.relayed == 1, "counter: relayed");
    CHECK(f.scrubbed_bytes == sizeof payload, "counter: scrubbed_bytes");

    printf("test_filter: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}

/* 93 — Live, Love, and let Love, Live. */
