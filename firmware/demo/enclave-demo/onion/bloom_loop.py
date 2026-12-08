#!/usr/bin/env python3
################################################################################
# BLOOM_LOOP.py — THE BLOOM: CODE BUILT FROM THE SIM, IMPROVING THE SIM
#
#   "Yes like a blooming onion."
#   — the founder, commissioning this work, 2026-12-07 14:51 EST
#
# WHAT THIS PROGRAM DOES
#   Runs the self-improving loop over blooming_onion_sim.py (SIM v0):
#   each cycle, the sim GENERATES candidate gates from its own state —
#   pairs drawn from the 231-pair lattice over the 22-token alphabet
#   (the founder's adopted design motif, credited in the sim's header;
#   a motif, never evidence) — VERIFIES every candidate against the
#   root (root_corpus.py: the fixed corpus + the plates' hard
#   invariants), and SEATS what passes into the next sim version.
#   What fails is logged with its coordinate. Marked, never vanished.
#   Three cycles run for this first strike.
#
# THE ROOT DOES NOT MOVE
#   Before the first cycle and after the last, this driver hashes
#   root_corpus.py and the plates index. The loop opens both
#   read-only. If the hashes part, the run reports it and the bloom's
#   numbers are worthless — the onion's petals are honest only
#   because the root they hang from cannot be edited by the bloom.
#
# SEATING LAW (a candidate is seated only if ALL hold)
#   1. It introduces NO new hard-invariant violation beyond those
#      the current policy already carries.
#   2. It strictly improves the measured score (atomic decisions
#      correct, then whole cases passed, then fewer violations).
#   A candidate that improves nothing is not seated. A cycle that
#   improves nothing prints that. Improvement is MEASURED against
#   the fixed corpus — pass rate, refusal-path coverage, violations
#   found and fixed — never asserted.
#
# GENERATED CODE
#   After each cycle the seated policy is written out as a Python
#   module under generated/policy_vN.py — code built FROM the
#   simulation, which the next version of the simulation runs on.
#   The final verification of this run re-imports policy_v3.py from
#   disk and re-scores it, so the generated code itself is what the
#   closing numbers describe.
#
# TIER: SIM. Everything this driver produces is simulation-lane,
#   per Plate III. Nothing here touches a device, a tree, or REAL.
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
# Anno V:xii e.n. (2026-12-07 e.v.). Method: Scientific Illuminism. 93.
################################################################################

import hashlib
import importlib.util
import json
import os
import sys
from copy import deepcopy

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import root_corpus
import blooming_onion_sim as sim

HERE = os.path.dirname(os.path.abspath(__file__))
PLATES_INDEX = os.path.join(
    HERE, "..", "plates", "PLATES-INDEX.md")
MAX_SEATINGS_PER_CYCLE = 6
CYCLES = 3


# --- The root's hash ------------------------------------------------------------
def root_hash():
    # MECHANISM: SHA-256 over the corpus file and the plates index,
    #   in a fixed order. Taken before cycle 1 and after cycle 3.
    h = hashlib.sha256()
    for path in (os.path.join(HERE, "root_corpus.py"), PLATES_INDEX):
        with open(path, "rb") as f:
            h.update(f.read())
    return h.hexdigest()


# --- Candidate generation ---------------------------------------------------------
def candidate_pool(policy):
    """Every single-gate mutation of the current policy: each addition
    from the 231-pair lattice (per applicable kind) and each removal
    of a seated gate. Deterministic order — the bloom is reproducible.
    """
    pool = []
    for kind in ("DENY", "BLOCK", "SCRUB", "REFUSE"):
        for gate in sim.PAIR_SPACE:
            if gate not in policy[kind]:
                pool.append(("ADD", kind, gate))
    # MECHANISM: REQUIRE gates are the one kind with a shape: (X, ANCHOR).
    for token in sim.TOKENS:
        if token == "ANCHOR":
            continue
        gate = frozenset({token, "ANCHOR"})
        if gate not in policy["REQUIRE"]:
            pool.append(("ADD", "REQUIRE", gate))
    for kind in sim.GATE_KINDS:
        for gate in sorted(policy[kind], key=lambda g: sorted(g)):
            pool.append(("REMOVE", kind, gate))
    return pool


def apply(policy, mutation):
    op, kind, gate = mutation
    new = deepcopy(policy)
    if op == "ADD":
        new[kind].add(gate)
    else:
        new[kind].discard(gate)
    return new


def gate_name(mutation):
    op, kind, gate = mutation
    return f"{op} {kind} gate {'+'.join(sorted(gate))}"


def score_of(policy):
    """(evaluation, violations) — the two numbers every decision rides on."""
    ev = sim.evaluate(policy, root_corpus.CASES)
    viols = sim.invariant_violations(policy, root_corpus.HARD_INVARIANTS)
    return ev, viols


def refusal_coverage(ev):
    passed = sum(1 for cid in root_corpus.REFUSAL_CASES if ev["per_case"][cid])
    return passed, len(root_corpus.REFUSAL_CASES)


def metrics_line(ev, viols):
    rc, rt = refusal_coverage(ev)
    return {
        "cases_passed": ev["cases_passed"],
        "cases_total": ev["cases_total"],
        "pass_rate_pct": round(100.0 * ev["cases_passed"] / ev["cases_total"], 1),
        "atomics_correct": ev["atomics_correct"],
        "atomics_total": ev["atomics_total"],
        "refusal_passed": rc,
        "refusal_total": rt,
        "violations": len(viols),
        "cube": ev["cube"],
        "cube_distance": ev["cube_distance"],
        "failing_cases": sorted(
            cid for cid, ok in ev["per_case"].items() if not ok),
    }


# --- Generated policy modules -----------------------------------------------------
def write_policy_module(policy, version, metrics):
    """Write the seated policy as runnable code: generated/policy_vN.py.

    This is the loop's literal product — code built from the
    simulation. The module is self-contained and importable; the
    run's final verification imports it back from disk.
    """
    path = os.path.join(HERE, "generated", f"policy_v{version}.py")
    lines = [
        "#!/usr/bin/env python3",
        "#" * 76,
        f"# POLICY_v{version}.py — GENERATED BY THE BLOOM LOOP  [SIM]",
        "#",
        "#   This module was not hand-written. bloom_loop.py generated it",
        "#   from the simulation's own state: every gate below was proposed",
        "#   by the loop, verified against the immovable root corpus, and",
        "#   seated only on measured improvement. It is the policy the",
        "#   next version of the simulation runs on.",
        "#",
        f"#   Seated at cycle {version}: cases {metrics['cases_passed']}/"
        f"{metrics['cases_total']} ({metrics['pass_rate_pct']}%), "
        f"atomics {metrics['atomics_correct']}/{metrics['atomics_total']}, "
        f"violations {metrics['violations']}, cube {tuple(metrics['cube'])}.",
        "#",
        "#   TIER: SIM. Simulation logic only; no claim about any device.",
        "#   Authorship attributed exclusively to Johnathan 'Qasparr'",
        "#   Monroe (Greek, -ARR, All Rights Reserved, Without Prejudice).",
        "#   Anno V:xii e.n. (2026-12-07 e.v.). 93.",
        "#" * 76,
        "",
        "POLICY = {",
    ]
    for kind in sim.GATE_KINDS:
        gates = sorted(policy[kind], key=lambda g: sorted(g))
        rendered = ", ".join(
            "frozenset({%s})" % ", ".join(f'"{t}"' for t in sorted(g))
            for g in gates)
        lines.append(f'    "{kind}": {{{rendered}}},')
    lines.append("}")
    lines.append("")
    lines.append("# 93 — Live, Love, and let Love, Live.")
    with open(path, "w") as f:
        f.write("\n".join(lines) + "\n")
    return path


def load_policy_module(version):
    path = os.path.join(HERE, "generated", f"policy_v{version}.py")
    spec = importlib.util.spec_from_file_location(f"policy_v{version}", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod.POLICY


# --- The bloom ----------------------------------------------------------------------
def main():
    hash_before = root_hash()
    policy = sim.v0_policy()
    ev, viols = score_of(policy)
    baseline = metrics_line(ev, viols)
    print("=" * 72)
    print("BLOOMING ONION — SIM v0 BASELINE  [SIM TIER]")
    print(f"  root hash (before): {hash_before}")
    print(f"  baseline: {json.dumps(baseline)}")

    run_log = {"root_hash_before": hash_before, "baseline": baseline,
               "cycles": []}

    for cycle in range(1, CYCLES + 1):
        seated = []
        rejected_for_violation = {}   # gate name -> [coordinates]
        evaluated = 0
        current_ev, current_viols = score_of(policy)
        current_viol_keys = {(v[0], v[1]) for v in current_viols}

        for _ in range(MAX_SEATINGS_PER_CYCLE):
            best = None  # (score_tuple, mutation, ev, viols)
            for mutation in candidate_pool(policy):
                cand = apply(policy, mutation)
                ev_c, viols_c = score_of(cand)
                evaluated += 1
                viol_keys = {(v[0], v[1]) for v in viols_c}
                new_viols = viol_keys - current_viol_keys
                if new_viols:
                    # The root's gate refuses this petal. Log it with
                    # its coordinate; it is never seated, and the log
                    # keeps it. Marked, never vanished.
                    rejected_for_violation.setdefault(
                        gate_name(mutation), sorted(
                            f"{i} @ {c}" for i, c in new_viols))
                    continue
                score = (ev_c["atomics_correct"], ev_c["cases_passed"],
                         -len(viols_c))
                cur_score = (current_ev["atomics_correct"],
                             current_ev["cases_passed"], -len(current_viols))
                if score > cur_score and (best is None or score > best[0]):
                    best = (score, mutation, ev_c, viols_c)
            if best is None:
                break  # no petal in the lattice improves this layer
            _, mutation, current_ev, current_viols = best
            policy = apply(policy, mutation)
            current_viol_keys = {(v[0], v[1]) for v in current_viols}
            seated.append(gate_name(mutation))
            print(f"  cycle {cycle}: seated {gate_name(mutation)}")

        ev, viols = score_of(policy)
        metrics = metrics_line(ev, viols)
        module_path = write_policy_module(policy, cycle, metrics)
        cycle_record = {
            "cycle": cycle,
            "candidates_evaluated": evaluated,
            "seated": seated,
            "rejected_for_violation": rejected_for_violation,
            "metrics": metrics,
            "policy_module": os.path.relpath(module_path, HERE),
        }
        run_log["cycles"].append(cycle_record)
        _write_cycle_log(cycle_record)
        print(f"  cycle {cycle} metrics: {json.dumps(metrics)}")
        if not seated:
            print(f"  cycle {cycle}: NO IMPROVEMENT — printed as found.")

    # --- Final verification: the generated code, re-imported, is the sim now.
    final_policy = load_policy_module(CYCLES)
    ev_f, viols_f = score_of(final_policy)
    final_metrics = metrics_line(ev_f, viols_f)
    hash_after = root_hash()
    run_log["final_from_generated_module"] = final_metrics
    run_log["root_hash_after"] = hash_after
    run_log["root_unchanged"] = hash_before == hash_after
    with open(os.path.join(HERE, "logs", "bloom-log.json"), "w") as f:
        json.dump(run_log, f, indent=2)
    print("=" * 72)
    print(f"FINAL (from generated/policy_v{CYCLES}.py, re-imported): "
          f"{json.dumps(final_metrics)}")
    print(f"root hash (after):  {hash_after}")
    print(f"root unchanged: {hash_before == hash_after}")
    print("TIER: SIM — logic validated in simulation only, per Plate III. "
          "No claim about any physical device is made or implied.")


def _write_cycle_log(record):
    m = record["metrics"]
    lines = [
        f"# Bloom cycle {record['cycle']} — log  [SIM]",
        "",
        f"Candidates evaluated: {record['candidates_evaluated']}",
        f"Cases: {m['cases_passed']}/{m['cases_total']} "
        f"({m['pass_rate_pct']}%) · atomics {m['atomics_correct']}/"
        f"{m['atomics_total']} · refusal coverage {m['refusal_passed']}/"
        f"{m['refusal_total']} · violations {m['violations']} · "
        f"cube {tuple(m['cube'])} (distance {m['cube_distance']})",
        f"Policy module: {record['policy_module']}",
        "",
        "## Seated this cycle (passed the root's gate)",
    ]
    lines += [f"- {s}" for s in record["seated"]] or ["- (none)"]
    lines += ["", "## Rejected at the root's gate (new invariant violation)"]
    if record["rejected_for_violation"]:
        for name, coords in sorted(record["rejected_for_violation"].items()):
            lines.append(f"- {name}: " + "; ".join(coords))
    else:
        lines.append("- (none)")
    lines += ["", "## Corpus cases still failing at this coordinate"]
    lines += [f"- {c}" for c in m["failing_cases"]] or ["- (none)"]
    lines += ["", "TIER: SIM. Marked, never vanished."]
    path = os.path.join(HERE, "logs", f"cycle-{record['cycle']}.md")
    with open(path, "w") as f:
        f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()

# 93 — Live, Love, and let Love, Live.
