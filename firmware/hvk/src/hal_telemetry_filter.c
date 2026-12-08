/*
 * 93
 * hal_telemetry_filter.c — the adjudicator of Plate II, stratum II.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * The verdict table, which is the whole law of this file:
 *   - operational-only content          -> PASS_LOCAL (it is the
 *     device's own health, not telemetry; it never leaves either)
 *   - any telemetry class, no consent   -> DROP
 *   - telemetry, consent, destination
 *     other than the Twin Synergy gate  -> DROP (consent is not a
 *     general licence; it names one road)
 *   - telemetry, consent, Twin Synergy  -> RELAY, scrubbed
 *   - telemetry addressed LOCAL         -> DROP (telemetry has no
 *     local pass; "stays on device" is what dropping means, the
 *     event itself is not forwarded to any consumer)
 */

#include "hal_telemetry_filter.h"

#include <string.h>

/* MECHANISM: the redaction record that replaces a relayed payload.
 * A fixed banner plus the class mask, so the gateway learns that
 * something was relayed and of what kind — and nothing else. */
static const char HVK_REDACTION_BANNER[] = "HVK-SCRUBBED class=0x";

void hvk_filter_init(hvk_filter *f)
{
    /* DOCTRINE: consent starts at 0. The filter is born refusing. */
    memset(f, 0, sizeof *f);
    f->consent_opt_in = 0;
}

void hvk_filter_set_consent(hvk_filter *f, int opt_in)
{
    f->consent_opt_in = opt_in ? 1 : 0;
}

hvk_verdict hvk_filter_adjudicate(hvk_filter *f,
                                   const hvk_tlm_event *ev,
                                   uint8_t *scrub_buf, size_t scrub_cap,
                                   size_t *scrub_len)
{
    f->seen++;

    /* MECHANISM: operational-only traffic is not telemetry at all.
     * It passes to local consumers and is never relayed. */
    if ((ev->classes & HVK_TLM_TELEMETRY_MASK) == 0) {
        f->passed_local++;
        return HVK_PASS_LOCAL;
    }

    /* From here the event carries telemetry. */

    /* DOCTRINE: no consent, no movement — whatever the destination,
     * including the sanctioned gateway. */
    if (!f->consent_opt_in) {
        f->dropped++;
        return HVK_DROP;
    }

    /* DOCTRINE: consent names exactly one road. Any other
     * destination — local consumers included — is a drop. */
    if (ev->destination != HVK_DEST_TWIN_SYNERGY) {
        f->dropped++;
        return HVK_DROP;
    }

    /* RELAY, scrubbed. MECHANISM: the scrubbed copy is the banner
     * plus the hex class mask; the original payload bytes never
     * enter the relay buffer. */
    if (scrub_buf && scrub_cap > 0) {
        static const char hexd[] = "0123456789abcdef";
        size_t n = 0;
        size_t i;
        for (i = 0; HVK_REDACTION_BANNER[i] && n + 1 < scrub_cap; i++)
            scrub_buf[n++] = (uint8_t)HVK_REDACTION_BANNER[i];
        if (n + 3 < scrub_cap) {
            uint32_t m = ev->classes & HVK_TLM_TELEMETRY_MASK;
            scrub_buf[n++] = (uint8_t)hexd[(m >> 4) & 0xfu];
            scrub_buf[n++] = (uint8_t)hexd[m & 0xfu];
            scrub_buf[n++] = (uint8_t)'\n';
        }
        if (scrub_len)
            *scrub_len = n;
        f->scrubbed_bytes += (unsigned long)ev->payload_len;
    } else if (scrub_len) {
        *scrub_len = 0;
    }

    f->relayed++;
    return HVK_RELAY;
}

/* 93 — Live, Love, and let Love, Live. */
