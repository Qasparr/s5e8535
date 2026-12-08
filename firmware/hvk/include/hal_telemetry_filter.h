/*
 * 93
 * "OMNIA PII SCRUBBED BEFORE TRANSMISSION" — Plate II, the foot's rule.
 *
 * hal_telemetry_filter.h — the HAL Telemetry Filter of Plate II,
 * stratum II of the stack: framework apps above, the cross-platform
 * driver core below, and at this shield "TELEMETRY LEAKS BLOCKED."
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * MECHANISM: a pure, dependency-free adjudicator. It owns no I/O.
 *   Callers hand it an event; it returns a verdict and, when a relay
 *   is lawful, a scrubbed copy of the payload.
 * DOCTRINE: the house telemetry rule, drawn as a mechanism on the
 *   plate — telemetry is house-wide only on the user's revocable
 *   opt-in, and the sole sanctioned relay is the Twin Synergy
 *   gateway. Default is DROP, and default is a design choice, not
 *   an oversight: what is not consented does not move.
 */

#ifndef HVK_HAL_TELEMETRY_FILTER_H
#define HVK_HAL_TELEMETRY_FILTER_H

#include <stddef.h>
#include <stdint.h>

/* MECHANISM: event classes are a bitmask so one event can carry
 * several kinds of content at once; the filter judges the union. */
enum hvk_tlm_class {
    HVK_TLM_PII         = 1u << 0, /* names, identifiers, contacts   */
    HVK_TLM_LOCATION    = 1u << 1, /* where the device is             */
    HVK_TLM_USAGE       = 1u << 2, /* what the user does with it      */
    HVK_TLM_OPERATIONAL = 1u << 3  /* device health; not telemetry    */
};

/* MECHANISM: every class that is telemetry (as opposed to the
 * device's own operational health) in one mask. */
#define HVK_TLM_TELEMETRY_MASK \
    (HVK_TLM_PII | HVK_TLM_LOCATION | HVK_TLM_USAGE)

/* MECHANISM: destinations are named, not implied. Anything that is
 * not the one sanctioned gateway is HVK_DEST_OTHER, and OTHER never
 * receives telemetry, consented or not. */
enum hvk_tlm_dest {
    HVK_DEST_LOCAL = 0,          /* stays on the device             */
    HVK_DEST_TWIN_SYNERGY = 1,   /* the sole sanctioned gateway     */
    HVK_DEST_OTHER = 2           /* anywhere else: never            */
};

typedef struct hvk_tlm_event {
    uint32_t       classes;     /* bitmask of enum hvk_tlm_class   */
    const char    *origin;      /* naming subsystem, for the log   */
    const uint8_t *payload;
    size_t         payload_len;
    int            destination; /* enum hvk_tlm_dest               */
} hvk_tlm_event;

typedef enum hvk_verdict {
    HVK_DROP = 0,        /* the event does not move                 */
    HVK_PASS_LOCAL = 1,  /* operational content, stays on device    */
    HVK_RELAY = 2        /* scrubbed copy may leave via gateway     */
} hvk_verdict;

/* MECHANISM: the filter is a value type with counters; the counters
 * are the audit trail the bloom-out gate reads. */
typedef struct hvk_filter {
    int           consent_opt_in; /* revocable; 0 at init          */
    unsigned long seen;
    unsigned long dropped;
    unsigned long passed_local;
    unsigned long relayed;
    unsigned long scrubbed_bytes;
} hvk_filter;

void hvk_filter_init(hvk_filter *f);

/* DOCTRINE: consent is a switch the user can throw back at any
 * time; revoking takes effect on the very next event. */
void hvk_filter_set_consent(hvk_filter *f, int opt_in);

/* MECHANISM: judge one event. On HVK_RELAY, writes the scrubbed
 * payload into scrub_buf (payload bytes replaced by the redaction
 * record; *scrub_len set). Scrubbing never mutates the caller's
 * original payload. */
hvk_verdict hvk_filter_adjudicate(hvk_filter *f,
                                   const hvk_tlm_event *ev,
                                   uint8_t *scrub_buf, size_t scrub_cap,
                                   size_t *scrub_len);

#endif /* HVK_HAL_TELEMETRY_FILTER_H */

/* 93 — Live, Love, and let Love, Live. */
