# ON-DEVICE DEMO KIT — COMPLETION REPORT

Founder's order (2026-12-07 17:50 EST): "Keep going until we have
all we need to run a demo on device via termux." The kit is built,
verified desk-side on ARM64, and seated. What remains is the
founder's own run — by design: no device was connected from here,
nothing was installed anywhere, nothing published.

## The kit

Seat: `files/on-device-demo/` — this report, `MANIFEST.sha256`
(13/13 entries verified after seating), and the founder's folder
`enclave-demo/`:

- `run-demo.sh` — environment check, four acts, closing summary
  with the scope line on its face.
- `RUN-SHEET.md` — the one-page sheet in the Stage D Termux
  style: the road, the two pastes, success line by line.
- `bin/` — test_filter, test_core, test_touch, test_nfc,
  test_seats: statically linked AArch64 ELF, built from the
  strikes' own sources, unmodified.
- `onion/` — blooming_onion_sim.py, root_corpus.py, bloom_loop.py
  (byte-identical to the seated originals, hash-proven).
- `plates/PLATES-INDEX.md` — the root's other half; the bloom's
  root hash covers it, so it travels with the corpus.
- `cleo/` — cleo-ephemeris.json (the eight-year desk table,
  byte-identical) and cleo_face.py, the on-device consumer
  written for this kit to MECHANISM-DESIGN §III.

## The port road, and why

**Statically linked AArch64 ELF** via the host's
aarch64-linux-gnu-gcc (`-static`), from the same sources the
chamber batteries ran. The chamber's own builds are glibc-dynamic
— their interpreter and libraries do not exist under Android's
bionic, so shipping them would have shipped a demo that cannot
start. A static ELF names no interpreter and consults no host
library; Android's kernel loads it and Termux's home may execute
it. That is the whole road, and it is sound. The NDK was not
needed and not fetched; no bionic-linked artifact is claimed.
Sources carry no dlopen/NSS calls (grep-verified), so static
glibc's known soft spots are never touched. Minimum kernel in
the ELFs: 3.7.0 — the A16's kernel is far past it.

## Desk-side ARM64 verification (qemu-aarch64 user mode)

Every binary was executed under ARM64 emulation before delivery:

- test_filter: **16 checks, 0 failures** (in-chamber: 16/16)
- test_core: **38 checks, 0 failures** (in-chamber: 38/38) —
  including its honest line, "DRM node: none answered in this
  chamber (printed, not failed)"
- test_touch: **21/21** · test_nfc: **11/11** · test_seats:
  **50/50** (in-chamber HDEV total: 82/82)

The bloom was run from a clean copy of the kit layout (plates
sibling in place): three cycles, final **25/25 cases, 233/233
atomics, 100.0%**, root hash `74409309…dcedd227` **unchanged** —
the identical hash the desk's original run struck, proving the
shipped corpus and plates index are the root itself. Desk time
4.2 s; the phone will be slower, and the sheet says so.

The CLEO consumer was struck desk-side at fixed instants:
2026-12-07T18:03Z returns **Moon 10 / Day 11, dies Lunae,
Anno V:xii** — the desk's own face for that date, count fields
exact; Sol 15°39′ Sagittarius (the visualization's capture read
15°38′ at its neighbouring instant; the Moon likewise within
1′ — instant differences, printed here rather than smoothed).
2027-03-19 returns **Day Out of Time**, as the table's record
foretells; an instant past 2034-12-07 returns the mechanism's
silence, verbatim.

`run-demo.sh` passed `bash -n`; its per-act verdicts read the
programs' own exit codes (all five batteries exit 0 on pass,
verified under emulation).

## The delivery road

The founder's standing road, printed in the RUN-SHEET: the desk
hands him the **12 loose files** (never a zip) by muse.ai links;
he opens each in Chrome Dev; they land in Downloads; one paste
moves them into Termux home (Android executes nothing from
shared storage) and runs the demo. The only install is Termux's
own Python (`pkg install python`), his hand, named in the sheet.

## UNVERIFIED-ON-DEVICE — the coordinates only his run closes

1. **Execution under the A16's own kernel and Termux build.**
   The binaries are proven on ARM64 under emulation and are
   interpreter-free; the device's exec of them is the demo
   itself, not a desk claim.
2. **Termux's Python running the bloom and the consumer.**
   Both are stdlib-only, version-plain Python, desk-verified on
   CPython 3.12; Termux's interpreter version on his phone is
   his to meet at the run.
3. **Zone data for America/Detroit on device.** The consumer
   uses it when present and otherwise falls back to the device's
   local date, printing the fallback on the face — the count
   cannot be silently mis-anchored, but which road it took is
   known only on device.
4. **Act 3's duration on the Exynos 1330.** Desk: 4.2 s. The
   sheet promises "may take a minute," an estimate, not a
   measurement.

Nothing else stands between the kit and the run.

All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
