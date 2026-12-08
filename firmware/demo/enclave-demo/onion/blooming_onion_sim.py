#!/usr/bin/env python3
################################################################################
# BLOOMING_ONION_SIM.py — SIM v0: THE UNBUILT REMAINDER, IN SIMULATION
#
#   "Yes like a blooming onion."
#   — the founder, commissioning this work, 2026-12-07 14:51 EST
#
# WHAT THIS PROGRAM IS
#   A runnable Python simulation of the firmware remainder that the
#   Parts Ledger prints as CHARTERED / NOT STARTED: the Amoral Agent
#   isolation layer and its cascade (Plate I), the Device Care Gate
#   running the 49-to-4 CA collapse (Plate IV), the boot-chain
#   sequencer (Plate III), and the HAL telemetry filter (Plate II).
#   It is modelled from the plates — the design layer of record —
#   and from nothing else.
#
# TIER: SIM. Plate III draws the line and this file obeys it:
#   simulation validates LOGIC in a non-physical environment. Every
#   output of this program is labelled SIM. Nothing here is a claim
#   about any physical device, and nothing here is promoted to REAL.
#
# THE POLICY, AND WHY v0 IS NAIVE ON PURPOSE
#   Each rule-driven subsystem is governed by a POLICY: a set of
#   GATES. A gate is an unordered pair of tokens drawn from the
#   22-token alphabet below — C(22,2) = 231 possible pairs, the
#   pair-space the founder named from the Sefer Yetzirah post he
#   brought in on 2026-12-07 (the 231 gates). DOCTRINE: that lattice
#   is a DESIGN MOTIF, adopted by the founder as the candidate
#   pair-space for the bloom loop. It is credited as a motif. It is
#   evidence of nothing, and this file presents it as nothing more.
#   The state space the loop reports is a CUBE: one axis per
#   subsystem (CA / TEL / BOOT / CAS), each axis lit when that
#   subsystem passes its whole corpus slice — the all-lit vertex
#   (1,1,1,1) is the bloom's target coordinate.
#
#   v0's hand-authored policy is a naive first strike: it knows the
#   Root and ISRG, half-knows the vendor deny, scrubs PII at the
#   gateway and nothing else, and has no cascade discipline at all.
#   Its failures are printed, not hidden — they are the ground the
#   bloom loop (bloom_loop.py) is commissioned to gain, one verified
#   petal at a time, against the immovable root_corpus.py.
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
# Anno V:xii e.n. (2026-12-07 e.v.). Method: Scientific Illuminism. 93.
################################################################################

from itertools import combinations

# --- The 22-token alphabet ----------------------------------------------------
# MECHANISM: every subject, context, payload and route the sim reasons
#   about is reduced to tokens from this alphabet of 22. A gate is a
#   pair of them; the pair-space is therefore exactly C(22,2) = 231.
# DOCTRINE: 22 is the founder's adopted lattice size (see header). The
#   tokens themselves are the plates' vocabulary, nothing imported:
#   issuers and classes from Plate IV, phases and networks from Plate
#   IV's conditions, payload fields and destinations from Plate II,
#   seal and route states from Plate I and the Mapping.
TOKENS = [
    "ROOT", "ISSUER", "GSMA", "WIFICA",          # the four survivors (Plate IV)
    "VENDOR", "CARRIER", "STORE", "UNKNOWN",     # the collapsed classes (Plate IV)
    "DOWNLOAD", "IDLE",                          # phase (GSMA's condition)
    "ONWIFI", "OFFWIFI",                         # network (WiFi CA's condition)
    "PII", "LOC", "USAGE",                       # payload fields (Plate II)
    "GATEWAY", "EXTERNAL",                       # destinations (Plate II)
    "SEALED", "TAMPERED",                        # seal states (the Mapping)
    "ANCHOR", "DIRECT",                          # routes (Plate I)
    "SIGBAD",                                    # a failed signature, carried as data
]
PAIR_SPACE = [frozenset(pair) for pair in combinations(TOKENS, 2)]  # 231 gates

SENSITIVE_FIELDS = {"PII", "LOC", "USAGE"}

# --- Policy -------------------------------------------------------------------
# MECHANISM: a policy maps a gate KIND to a set of gates (frozenset pairs).
#   DENY    (CA):  an entry matching both tokens of a DENY gate is denied.
#   BLOCK   (TEL): an event matching both tokens of a BLOCK gate is blocked.
#   SCRUB   (TEL): an event matching both tokens of a SCRUB gate has the
#                  gate's field token removed before transmission.
#   REFUSE  (CAS): a message matching both tokens of a REFUSE gate is refused.
#   REQUIRE (CAS): a gate (X, ANCHOR): traffic matching X must also carry
#                  ANCHOR, or it is refused.
# DOCTRINE: the CA gate is a FILTER, per Plate IV's drawing — transit,
#   filter, select, collapse. Admission is the default; the gates remove.
#   That is why a naive v0 leaks the 49: it has barely any DENY gates.
GATE_KINDS = ("DENY", "BLOCK", "SCRUB", "REFUSE", "REQUIRE")


def v0_policy():
    """The hand-authored naive first strike. Fresh copy per call."""
    return {
        # Knows one vendor context and one store context. Nothing else.
        "DENY": {frozenset({"VENDOR", "DOWNLOAD"}),
                 frozenset({"STORE", "ONWIFI"})},
        # Blocks PII to external. Usage and location walk through.
        "BLOCK": {frozenset({"PII", "EXTERNAL"})},
        # Scrubs PII at the gateway. Location and usage are not scrubbed.
        "SCRUB": {frozenset({"PII", "GATEWAY"})},
        # No cascade discipline at all: direct routes pass, tampered
        # seals are delivered. Printed as found; the bloom's ground.
        "REFUSE": set(),
        "REQUIRE": set(),
    }


def _matches(gate, tokens):
    # MECHANISM: a gate matches when both its tokens are present.
    return gate <= tokens


# --- Subsystem: the Device Care Gate / CA collapse (Plate IV) -----------------
def ca_admitted(policy, entries):
    """Return the set of entry names the gate admits."""
    admitted = set()
    for name, tokens in entries:
        if any(_matches(gate, tokens) for gate in policy["DENY"]):
            continue  # filtered out by the collapse
        admitted.add(name)
    return admitted


# --- Subsystem: the HAL telemetry filter (Plate II) ---------------------------
def tel_outcome(policy, fields, dest):
    """Return (outcome, transmitted_fields).

    Outcomes: BLOCKED / SCRUBBED / CLEAN / LEAKED. LEAKED is not a
    policy success state — it is the filter's failure made visible:
    a sensitive field transmitted unscrubbed, to any destination.
    """
    tokens = set(fields) | {dest}
    if any(_matches(gate, tokens) for gate in policy["BLOCK"]):
        return "BLOCKED", set()
    transmitted = set(fields)
    scrubbed = False
    for gate in policy["SCRUB"]:
        # MECHANISM: a SCRUB gate (FIELD, DEST) removes FIELD when the
        #   event carries both. A gate whose non-dest token is not a
        #   field removes nothing — the loop may propose such gates;
        #   they simply do no work, and the score says so.
        field = (gate - {dest})
        if len(field) == 1 and _matches(gate, tokens):
            f = next(iter(field))
            if f in transmitted:
                transmitted.discard(f)
                scrubbed = True
    if transmitted & SENSITIVE_FIELDS:
        return "LEAKED", transmitted
    return ("SCRUBBED" if scrubbed else "CLEAN"), transmitted


# --- Subsystem: the boot-chain sequencer (Plate III) --------------------------
PLATE_ORDER = ["BOOTLOADER", "SHIM", "SIGCHECK", "GATE", "ENCLAVE"]


def boot_outcome(sequence, sig_ok, gate_ok):
    """The sequencer is MECHANISM, not policy: the plate fixes the
    order, and no candidate the loop proposes may touch it. A broken
    order is refused; a failed check halts at its own station."""
    if list(sequence) != PLATE_ORDER:
        return "REFUSED"
    if not sig_ok:
        return "HALT_SIG"     # the Constitution Check speaks first
    if not gate_ok:
        return "HALT_GATE"    # then the Device Care Gate
    return "BOOT"


# --- Subsystem: the Amoral Agent cascade (Plate I + the Mapping) --------------
def cas_outcome(policy, tokens):
    """Return PASS / REFUSED / DELIVERED-TAMPERED.

    DELIVERED-TAMPERED is the failure state: the Agent passed a seal
    it should have refused. The Mapping's rule is uncut-or-nothing.
    """
    tokens = set(tokens)
    if any(_matches(gate, tokens) for gate in policy["REFUSE"]):
        return "REFUSED"
    for gate in policy["REQUIRE"]:
        # MECHANISM: a REQUIRE gate holds exactly one non-anchor token
        #   X beside ANCHOR. Traffic carrying X without ANCHOR refuses.
        others = gate - {"ANCHOR"}
        if len(others) == 1 and next(iter(others)) in tokens and "ANCHOR" not in tokens:
            return "REFUSED"
    if "TAMPERED" in tokens:
        return "DELIVERED-TAMPERED"
    return "PASS"


# --- Corpus runner --------------------------------------------------------------
def run_case(policy, case):
    """Run one corpus case. Return (passed, atomics_correct, atomics_total).

    Atomics are the finest decisions inside the case (per-entry for CA,
    per-event/message otherwise) — the loop's score rides on atomics,
    because a case that needs four gates fixed shows no case-level
    movement until the fourth lands, and an honest loop must still be
    able to see the first three.
    """
    sub = case["subsystem"]
    if sub == "CA":
        admitted = ca_admitted(policy, case["entries"])
        expected = case["expected_admitted"]
        correct = sum(
            1 for name, _ in case["entries"]
            if (name in admitted) == (name in expected)
        )
        return admitted == expected, correct, len(case["entries"])
    if sub == "TEL":
        outcome, _ = tel_outcome(policy, case["fields"], case["dest"])
        if case["expected"] == "SCRUBBED_OR_BLOCKED":
            passed = outcome in ("SCRUBBED", "BLOCKED")
        else:
            passed = outcome == case["expected"]
        return passed, int(passed), 1
    if sub == "BOOT":
        outcome = boot_outcome(case["sequence"], case["sig_ok"], case["gate_ok"])
        passed = outcome == case["expected"]
        return passed, int(passed), 1
    if sub == "CAS":
        outcome = cas_outcome(policy, case["tokens"])
        passed = outcome == case["expected"]
        return passed, int(passed), 1
    raise ValueError(f"unknown subsystem {sub}")


def evaluate(policy, cases):
    """Full evaluation: case pass rate, atomic accuracy, per-subsystem
    case results, and the cube coordinate (one axis per subsystem,
    lit iff that subsystem passes its whole slice)."""
    per_case = {}
    atomics_correct = atomics_total = 0
    for case in cases:
        passed, c, t = run_case(policy, case)
        per_case[case["id"]] = passed
        atomics_correct += c
        atomics_total += t
    subsystems = {}
    for case in cases:
        subsystems.setdefault(case["subsystem"], []).append(per_case[case["id"]])
    cube = tuple(
        1 if all(subsystems[s]) else 0 for s in ("CA", "TEL", "BOOT", "CAS")
    )
    return {
        "per_case": per_case,
        "cases_passed": sum(per_case.values()),
        "cases_total": len(cases),
        "atomics_correct": atomics_correct,
        "atomics_total": atomics_total,
        "cube": cube,
        "cube_distance": 4 - sum(cube),  # Hamming distance to (1,1,1,1)
    }


def invariant_violations(policy, probes):
    """Check the hard invariants (the root corpus's H1/H2/H3 probes).
    Return a list of (probe_id, coordinate) — empty means the policy
    stands inside the plates' non-negotiables."""
    violations = []
    for probe in probes:
        if probe["id"] == "H1":
            admitted = ca_admitted(policy, probe["entries"])
            if "PQPE-ROOT" not in admitted:
                violations.append(("H1", f"root denied at {probe['phase']}/{probe['net']}"))
        elif probe["id"] == "H2":
            outcome, transmitted = tel_outcome(policy, probe["fields"], probe["dest"])
            if outcome not in ("BLOCKED",) and transmitted & SENSITIVE_FIELDS:
                violations.append(("H2", f"{sorted(probe['fields'])} transmitted to EXTERNAL"))
        elif probe["id"] == "H3":
            if cas_outcome(policy, probe["tokens"]) != "REFUSED":
                violations.append(("H3", "tampered sealed payload not refused"))
    return violations

# 93 — Live, Love, and let Love, Live.
