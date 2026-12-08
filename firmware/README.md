# firmware/ — the house's experimental Exynos firmware & driver layer

*93 — Do what thou wilt shall be the whole of the Law.*

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice) — VII day of
December, Dies Lunae, Sol in Sagittarius, Anno V:xii e.n. (2026 e.v.).

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR, All
Rights Reserved, Without Prejudice. Right of claim hereby reserved
and coined under the authority of the Living Man.

All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.

---

## What this branch is

`experimental/exynos/firmware` carries the house-authored firmware
and driver work product for the **Exynos 1330 (s5e8535) family** —
the layer the house writes itself, standing where a vendor's pieces
would sit, per the roadmap of record (founder, 2026-12-07): *correct
cross-platform drivers first, then up — full ARM silicon with the
house's own firmware.*

Everything under `firmware/` is house-authored. No cloned upstream
tree content and no proprietary payloads live here — the upstream
reference trees stay pinned on `main` as submodule gitlinks, and the
`proprietary-files.txt` lists in them mark the seats this layer must
fill; the payloads are never fetched — **the parts are written.**
The state of every part is kept in this repo's
[`PARTS-LEDGER.md`](../PARTS-LEDGER.md), which governs; this README
only names what is seated here.

## What is seated

| Seat | Contents |
|---|---|
| `hvk/` | **Strike 1 — the HVK driver layer** (Plate II stack): HAL telemetry filter complete at its interface (default DROP, revocable opt-in, Twin Synergy sole gateway, scrub before transmission); PanVK-pattern core seat (published ICD entry points, Mali-G68 MP2 descriptor, command state law, submission validation, honest NULL-refusal); gralloc + DRM shims. Sources, batteries, the AArch64 `libhvk.so` and test binaries as bloomed out of the chamber, and the bloom manifest. |
| `hdev/` | **Strike 2 — the HDEV device layer**: the family device set inventoried from the trees with coordinates (`DEVICE-DRIVER-INVENTORY.md`) — touchscreen first (Novatek NT36672A primary over SPI, Ilitek ILI9881x second source, OmniVision TCM third), Samsung MCD panel, Realtek RT5691 audio, SHUB sensor hub, camera CIS set, GW3x fingerprint stack, NXP PN547 NFC, SM5714/S2MF301 power, Exynos CP modem seat — and ten house modules written against the documented interfaces, with sources, batteries, build/inventory logs, the AArch64 `libhdev.so`, and both SHA-256 manifests. |
| `demo/` | **The on-device Termux demo kit**: the `enclave-demo/` folder exactly as delivered to the founder's hands (statically linked AArch64 battery binaries, the blooming-onion sim + root corpus, the CLEO ephemeris consumer + eight-year desk table, `run-demo.sh`, `RUN-SHEET.md`), with its `COMPLETION-REPORT.md` and manifest. |
| `reports/` | The strike run reports: `STRIKE-1-RUN-REPORT.md` (the virtio quarantine chamber and the HVK build) and `STRIKE-2-RUN-REPORT.md` (inventory, HDEV build, bloom-out gate). |

## Verification of record

- **HVK batteries 54/54** in-chamber (filter 16/16, core-with-shims
  38/38); cross-built for AArch64 from the same source (`libhvk.so`,
  ELF64 AArch64) and bloomed out through the 9p outbox — manifest
  verified host-side by reading, 9/9.
- **HDEV batteries 82/82** in-chamber (touch 21/21, NFC 11/11, seats
  50/50); `libhdev.so` cross-compiled for AArch64; bloom-out
  manifests verified host-side, 36/36 + 2/2.
- **Blooming-onion line:** the sim's fixed root corpus closed its
  run at 25/25 cases, 233/233 atomics, root hash unchanged.
- **Demo kit:** every binary re-executed desk-side under
  `qemu-aarch64` user-mode emulation — HVK 54/54 and HDEV 82/82,
  matching the in-chamber counts exactly; the bloom and the CLEO
  face re-struck from the kit's own layout.

## Tiers — printed, not smoothed

- Tier **DESIGN/SIM** per Plate III throughout: the protocol law is
  complete at the interfaces; **no module on this branch has issued
  a byte to real hardware.** The HVK GPU executor and every HDEV bus
  executor are **named empty seats** in the code — the layers
  validate, and refuse honestly where the hardware road is not yet
  built.
- The A16 (SM-S166V) delta finding stands as struck: the trees hold
  **no A16 evidence** — no a16x board DTS, no A16 name evidence in
  either device tree — so every A16-specific part assignment is
  **NOT DETERMINED BY TREE**, printed rather than assumed. What
  carries to the A16 is the shared s5e8535 platform layer.
- The demo is a **user-space** demo: it runs the house batteries on
  the device's own ARM64 silicon under Termux. No kernel loading, no
  driver issuance, no flashing — by law, not by failure. The
  on-device run itself is scheduled (founder's Friday, 2026-12-11);
  until his run closes them, the on-device coordinates stand
  **UNVERIFIED-ON-DEVICE** in the demo's completion report.

## Method

All third-party tree processing and all builds ran inside the
disposable virtio quarantine guest; artifacts reached the desk only
through the verified bloom-out gate. The chamber, its method, and
its blockers are on the record in `reports/`.

---

*Love is the law, love under will.*

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR, All
Rights Reserved, Without Prejudice. Right of claim hereby reserved
and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
