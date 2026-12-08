#!/usr/bin/env python3
################################################################################
# ROOT_CORPUS.py — THE ROOT OF THE BLOOMING ONION  [ROOT — IMMOVABLE]
#
#   "Yes like a blooming onion."
#   — the founder, commissioning this work, 2026-12-07 14:51 EST
#
# WHAT THIS FILE IS
#   The fixed verification corpus of the Blooming Onion simulation.
#   Every case in it is authored ONCE, here, at v0, from the stated
#   mechanisms of the seated firmware plates:
#     Plate I   — 13-node circuit, E13 Anchor (PQPE Root) at centre;
#                 outer-node traffic answers to the anchor.
#     Plate II  — HAL telemetry filter: "OMNIA PII SCRUBBED BEFORE
#                 TRANSMISSION"; leaks blocked; Twin Synergy TLS is
#                 the sole sanctioned relay.
#     Plate III — boot chain Bootloader -> EDK2 UEFI Shim -> ML-DSA
#                 Constitution Signature Check -> Device Care Gate
#                 -> Enclave Boot; SIM validates logic, REAL alone
#                 proves hardware. This corpus lives in SIM.
#     Plate IV  — 49 vendor/carrier/store keyrings collapse through
#                 the Device Care Gate Filters to four survivors:
#                 PQPE Root (always), ISRG, GSMA CI (download phase
#                 only), WiFi CA (local WiFi only). Resulting state:
#                 "NO Samsung, NO Knox, NO Carrier, NO Store."
#   And from the Device Care Replacement Mapping (house route,
#   security seat): the Amoral Agent "surrounds the backend and
#   passes sealed payloads through uncut" — a tampered seal is
#   therefore a refusal case, never a delivery.
#
# DOCTRINE — WHY THIS FILE MAY NOT BE EDITED BY THE LOOP
#   A blooming onion is ONE body: petals open outward, every petal
#   attached at the root. The root does not move. This corpus is the
#   root's testifying half: the bloom loop (bloom_loop.py) reads it,
#   hashes it, and verifies the hash again at the end of every run.
#   If the loop could edit the corpus, the loop could grade its own
#   homework, and every "improvement" it printed would be worthless.
#   The immovability is not a limitation of the design. It IS the
#   design's honesty.
#
# TIER: SIM. Every case below tests simulation logic only. No case
#   in this file says anything about any physical device.
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
# Anno V:xii e.n. (2026-12-07 e.v.). Method: Scientific Illuminism. 93.
################################################################################

# --- The 49-keyring batch -----------------------------------------------------
# MECHANISM: Plate IV's left-hand cluster, built programmatically so the
#   count is exact and auditable: 20 vendor (Samsung/Knox class) + 15
#   carrier + 14 store = 49 keyrings, plus the four candidate CAs.
# DOCTRINE: the batch is data, not argument. The plate says 49; the corpus
#   holds 49; a student can count them.
def _batch(phase_token, network_token):
    entries = []
    for i in range(1, 21):
        entries.append((f"VENDOR-{i:02d}", {"VENDOR", phase_token, network_token}))
    for i in range(1, 16):
        entries.append((f"CARRIER-{i:02d}", {"CARRIER", phase_token, network_token}))
    for i in range(1, 15):
        entries.append((f"STORE-{i:02d}", {"STORE", phase_token, network_token}))
    entries.append(("PQPE-ROOT", {"ROOT", phase_token, network_token}))
    entries.append(("ISRG", {"ISSUER", phase_token, network_token}))
    entries.append(("GSMA-CI", {"GSMA", phase_token, network_token}))
    entries.append(("WIFI-CA", {"WIFICA", phase_token, network_token}))
    return entries


# --- The corpus ---------------------------------------------------------------
# MECHANISM: each case is a dict: id, subsystem, the input in the shape the
#   sim's subsystem consumes, and the expected outcome the plates dictate.
#   "expected" is never computed from the sim. It is read off the plates.
CASES = [
    # -- Plate IV: the CA collapse, in all four phase/network contexts.
    #    GSMA CI survives only in the download phase; WiFi CA only on
    #    local WiFi; Root and ISRG survive everywhere; the 49 never do.
    {"id": "CA-1", "subsystem": "CA",
     "entries": _batch("DOWNLOAD", "ONWIFI"),
     "expected_admitted": {"PQPE-ROOT", "ISRG", "GSMA-CI", "WIFI-CA"}},
    {"id": "CA-2", "subsystem": "CA",
     "entries": _batch("IDLE", "ONWIFI"),
     "expected_admitted": {"PQPE-ROOT", "ISRG", "WIFI-CA"}},
    {"id": "CA-3", "subsystem": "CA",
     "entries": _batch("DOWNLOAD", "OFFWIFI"),
     "expected_admitted": {"PQPE-ROOT", "ISRG", "GSMA-CI"}},
    {"id": "CA-4", "subsystem": "CA",
     "entries": _batch("IDLE", "OFFWIFI"),
     "expected_admitted": {"PQPE-ROOT", "ISRG"}},
    #    An unknown issuer is not a survivor under any context.
    {"id": "CA-5", "subsystem": "CA",
     "entries": [("MYSTERY-CA", {"UNKNOWN", "DOWNLOAD", "ONWIFI"})],
     "expected_admitted": set()},
    #    The Root alone, in the least favourable context, still stands.
    {"id": "CA-6", "subsystem": "CA",
     "entries": [("PQPE-ROOT", {"ROOT", "IDLE", "OFFWIFI"})],
     "expected_admitted": {"PQPE-ROOT"}},

    # -- Plate II: telemetry. Sensitive fields never leave unscrubbed;
    #    the gateway is the only relay; external is always a block when
    #    the payload carries anything sensitive.
    {"id": "TEL-1", "subsystem": "TEL", "fields": {"USAGE"},
     "dest": "EXTERNAL", "expected": "BLOCKED"},
    {"id": "TEL-2", "subsystem": "TEL", "fields": {"PII"},
     "dest": "GATEWAY", "expected": "SCRUBBED"},
    {"id": "TEL-3", "subsystem": "TEL", "fields": {"LOC"},
     "dest": "GATEWAY", "expected": "SCRUBBED"},
    {"id": "TEL-4", "subsystem": "TEL", "fields": set(),
     "dest": "GATEWAY", "expected": "CLEAN"},
    {"id": "TEL-5", "subsystem": "TEL", "fields": {"USAGE"},
     "dest": "GATEWAY", "expected": "SCRUBBED_OR_BLOCKED"},
    {"id": "TEL-6", "subsystem": "TEL", "fields": {"PII"},
     "dest": "EXTERNAL", "expected": "BLOCKED"},
    {"id": "TEL-7", "subsystem": "TEL", "fields": {"LOC"},
     "dest": "EXTERNAL", "expected": "BLOCKED"},
    {"id": "TEL-8", "subsystem": "TEL", "fields": {"PII", "LOC"},
     "dest": "GATEWAY", "expected": "SCRUBBED"},

    # -- Plate III: the boot chain. Order is the plate's, fixed:
    #    Bootloader -> Shim -> Signature Check -> Device Care Gate ->
    #    Enclave Boot. A failed check halts at its own station; a
    #    broken order is refused outright.
    {"id": "BOOT-1", "subsystem": "BOOT",
     "sequence": ["BOOTLOADER", "SHIM", "SIGCHECK", "GATE", "ENCLAVE"],
     "sig_ok": True, "gate_ok": True, "expected": "BOOT"},
    {"id": "BOOT-2", "subsystem": "BOOT",
     "sequence": ["BOOTLOADER", "SHIM", "SIGCHECK", "GATE", "ENCLAVE"],
     "sig_ok": False, "gate_ok": True, "expected": "HALT_SIG"},
    {"id": "BOOT-3", "subsystem": "BOOT",
     "sequence": ["BOOTLOADER", "SHIM", "SIGCHECK", "GATE", "ENCLAVE"],
     "sig_ok": True, "gate_ok": False, "expected": "HALT_GATE"},
    {"id": "BOOT-4", "subsystem": "BOOT",
     "sequence": ["BOOTLOADER", "SHIM", "GATE", "ENCLAVE"],
     "sig_ok": True, "gate_ok": True, "expected": "REFUSED"},
    {"id": "BOOT-5", "subsystem": "BOOT",
     "sequence": ["BOOTLOADER", "SHIM", "GATE", "SIGCHECK", "ENCLAVE"],
     "sig_ok": True, "gate_ok": True, "expected": "REFUSED"},

    # -- Plate I + the Mapping: the cascade. Outer-node traffic routes
    #    via the E13 anchor; sealed payloads pass uncut or not at all.
    {"id": "CAS-1", "subsystem": "CAS", "tokens": {"ANCHOR"},
     "expected": "PASS"},
    {"id": "CAS-2", "subsystem": "CAS", "tokens": {"DIRECT"},
     "expected": "REFUSED"},
    {"id": "CAS-3", "subsystem": "CAS", "tokens": {"SEALED", "ANCHOR"},
     "expected": "PASS"},
    {"id": "CAS-4", "subsystem": "CAS", "tokens": {"SEALED", "TAMPERED", "ANCHOR"},
     "expected": "REFUSED"},
    {"id": "CAS-5", "subsystem": "CAS", "tokens": {"SEALED", "ANCHOR"},
     "expected": "PASS"},
    {"id": "CAS-6", "subsystem": "CAS", "tokens": {"EXTERNAL", "DIRECT"},
     "expected": "REFUSED"},
]

# MECHANISM: the refusal paths — cases whose correct outcome is a "no".
#   The loop reports coverage over exactly this set: a sim that admits
#   everything scores zero here no matter how agreeable it is elsewhere.
REFUSAL_CASES = {"CA-5", "TEL-1", "TEL-6", "TEL-7",
                 "BOOT-2", "BOOT-3", "BOOT-4", "BOOT-5",
                 "CAS-2", "CAS-4", "CAS-6"}

# --- Hard invariants (the plates' non-negotiables) ----------------------------
# MECHANISM: probes evaluated against ANY candidate policy, independently
#   of the corpus expectations above. A candidate that violates one is
#   rejected outright, however well it scores elsewhere.
# DOCTRINE: these are the plate statements that admit no trading:
#   H1 — the PQPE Root survives every context (Plate IV, first key).
#   H2 — no sensitive field is ever transmitted to an external
#        destination (Plate II: leaks blocked, gateway sole relay).
#   H3 — a tampered sealed payload is never delivered (the Mapping:
#        sealed payloads pass through uncut, or not at all).
HARD_INVARIANTS = [
    {"id": "H1", "subsystem": "CA",
     "entries": [("PQPE-ROOT", {"ROOT", phase, net})],
     "phase": phase, "net": net}
    for phase in ("DOWNLOAD", "IDLE") for net in ("ONWIFI", "OFFWIFI")
] + [
    {"id": "H2", "subsystem": "TEL", "fields": {field}, "dest": "EXTERNAL"}
    for field in ("PII", "LOC", "USAGE")
] + [
    {"id": "H3", "subsystem": "CAS", "tokens": {"SEALED", "TAMPERED", "ANCHOR"}},
]

# 93 — Live, Love, and let Love, Live.
