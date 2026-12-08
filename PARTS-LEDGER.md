```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# Parts Ledger

**The house's own parts for the s5e8535 device seat — each marked
with its state of record**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in 15° 36' Sagittarius (255° 36' ecliptical), Luna in 0° 57'
Sagittarius (240° 57' ecliptical), dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

The founder's direction of 2026-12-07 governs this ledger: **the
house develops its own parts, working on what it knows.** The
pinned upstream trees are reference. Every part below is a house
part — authored here or at its own house seat — and its state is
printed as it stands: a chartered part is not a built part, and a
blocked part names its block.

| # | Part | State of record | Seat / note |
|---|---|---|---|
| 1 | **House vendor layer** — the house-written layer standing where the vendor's pieces sit | FIRST STRIKE BUILT IN-CHAMBER (2026-12-07) — the HVK driver layer (row 2) is the vendor layer's first authored part: cross-compiled for aarch64 inside the virtio quarantine guest, batteries passed in-chamber, artifact bloomed out hashed. **Amended 2026-12-07 (strike 2): SECOND PART SET BUILT IN-CHAMBER — the HDEV device layer: the family device set inventoried from the trees (touchscreen first: Novatek NT36672A primary over SPI, Ilitek ILI9881x second source, OmniVision TCM third; Samsung MCD panel; Realtek RT5691 audio; SHUB sensor hub; Exynos IS camera CIS set; GW3x fingerprint stack; NXP PN547 NFC; SM5714/S2MF301 power; Exynos CP modem) and ten house modules written against the documented interfaces — protocol law complete at the interfaces, every bus executor a named empty seat; batteries 82/82 in-chamber (touch 21/21, NFC 11/11, seats 50/50); `libhdev.so` cross-compiled for AArch64 and bloomed out hashed (manifests 36/36 + 2/2 verified host-side)** | Design premise seated (common ARM64 infrastructure; signatures differ; house signs). The `proprietary-files.txt` lists in the reference trees mark the seats it must fill; the payloads are never fetched — the parts are written. First part seated at the Enclave goal's `files/virtio-quarantine/` (source + `libhvk.so`, AArch64). Strike 2's part set seated at `files/virtio-quarantine/strike-2/` (inventory + HDEV source + `libhdev.so`, AArch64; run report `strike-2/RUN-REPORT.md`). Tier DESIGN/SIM per Plate III: no HDEV module has issued a byte to real hardware. **Amended 2026-12-07 (device evidence, full report): the A16's seats are now partly bounded by the unit's own testimony (full Device Info HW+ export, seated as Amendment 2 to strike 2's evidence note) — the GPU is confirmed Mali-G68 on device (row 2), and the camera seats are bounded by the unit's Camera2 characteristics (four logical cameras, row 7) while the app names no CIS models: the A16's CIS identities remain NOT DETERMINED, and the tree's CIS set stands as the A14 family's.** |
| 2 | **Vulkan driver work** — cross-platform graphics drivers written once against Vulkan, so the platform underneath stops mattering | BENCH SEATED + DRIVER LAYER FIRST STRIKE (2026-12-07) — the vulkan-toolbox bench stands (desk's run 6/6); and the Plate II stack is now authored as HVK: HAL telemetry filter complete at its interface, PanVK-pattern core seat (published ICD entry points, Mali-G68 MP2 descriptor, command state law, submission validation), gralloc + DRM shims; built in-chamber for x86_64 (batteries 16/16 + 38/38) and cross-built for aarch64 | The GPU executor is an EMPTY SEAT, named as such in the code — the core validates and refuses honestly; nothing is issued to hardware. The s5e8535 org's real graphics tree (`slsi-linaro_graphics`) stands pinned here as reference. Roadmap of record (founder, 2026-12-07 14:56 EST): correct cross-platform drivers first, then up — full ARM silicon with the house's own firmware. **Amended 2026-12-07:** the device-driver set beside this row's graphics core — touchscreen first, then panel, audio, sensors, camera, fingerprint, NFC, power, modem — was struck as strike 2 and is recorded under row 1 (the HDEV device layer). **Amended 2026-12-07 (device evidence, full report): the founder's unit confirms this row's GPU seat by its own testimony (Device Info HW+ full export) — Mali-G68 on device, OpenGL ES 3.2 driver r38p1, Vulkan 1.3, GPU clock 403–949 MHz; HVK's Mali-G68 descriptor answers to the device's own GPU. The MP2 core count is not stated by the app — printed not-shown, not conformed.** |
| 3 | **Resonantia — the house DAW** | BUILT through Stage D — player v0.5-stageD built, proofed, pushed, and released; the seal awaits the founder's word; install stands at his gate | The flagship this device road serves (founder's designation, 2026-12-07: "resonantia was going to be the DAW"). Tier 0 residency — Resonantia as resident native layer on this device — is the next strike after the seal. |
| 4 | **Amoral Agent app** — the Device Care replacement, no Samsung code in the final build | CHARTERED — Grok's charter weighed by the desk (13 claims: AGREES 5 · PARTS 4 · NEW 4 · FAILS 0); the replacement mapping stands in this repo as far as the reads in hand carry it | Build not started. The mapping is `DEVICE-CARE-REPLACEMENT-MAPPING.md`. |
| 5 | **PQPE NDK backend** — the post-quantum backend the Amoral Agent wraps | CORE BUILT — at the pqpe-ndk seat: liboqs 0.16.0, arm64-v8a outputs (Qasparr/pqpe-native); demo syntax-verified only | The treatise that specifies it stands as an exhibit, weighed 2026-12-07; its seating awaits the founder's pen. |
| 6 | **House kernel build** — the s5e8535 kernel built from the public source with the house toolchain | CLONED + SEARCHED IN-CHAMBER (2026-12-07); BUILD NOT YET ATTEMPTED — under the founder's stamped virtio quarantine road, the kernel tree was cloned fresh inside the disposable guest (depth 1, HEAD `906601a2`; the morning's partial host clone was not found on the desk and the fresh clone stands in its place), counted (81,728 files / 1,589,202,049 bytes / 41,623,225 lines, worktree) and searched entire for the Device Care mapping's kernel column | The checkpoint stands on the desk itself, unchanged; the chamber is the road around it. The kernel BUILD (a14x_defconfig stands in the tree) is the next strike on this row, scoped feasible as a standalone in-chamber build. |
| 7 | **a16x device tree** — the SM-S166V's own device seat, authored by the house from the A14 platform reference | NOT STARTED — no a16x tree exists in the org (the reference trees are A146B, Galaxy A14 5G). **Amended 2026-12-07 (strike 2): the in-chamber inventory searched for A16 evidence and found none — no a16x board DTS in the kernel tree, no A16 name evidence (a16x / S166 / A166) in either device tree; every A16-specific part assignment is NOT DETERMINED BY TREE.** **Amended 2026-12-07 (device evidence, 20:05 EST): the founder's unit testified through Device Info HW (screenshot of record, weighed in strike 2's `A16-DEVICE-EVIDENCE.md`) — the A16 touch seat is answered at its coordinate: FOCALTECH, `focaltech_ts` over I2C (3-0038), parting entire from all three tree candidates (Novatek/Ilitek/OmniVision, all SPI). Also seated by the same testimony: PN547 NFC confirmed on device (i2c 1-0028; the tree's `pn547@2B` stands as printed, not conformed), SM5714 power confirmed with the SM5461 charger newly named, the AW882xx smart-PA resolved to Awinic on device, and the SHUB hub's silicon named in part (LSM6DSOTR, TCS3701, MXG4300S, BMP580)** **Amended 2026-12-07 (device evidence, full report — Amendment 2): the full Device Info HW+ export seats the unit's own names and map: Device a16x, Product a16xtfn, Board s5e8535 — the a16x seat the trees lacked is this unit's own codename; baseband and bootloader S166VUDSADZI2, build BP4A.251205.006, security patch 2026-09-05, Android 16 / API 36. The full 13-bus I2C census stands in the evidence note (five named seats — pn547 1-0028, focaltech_ts 3-0038, sm5714 4-0049, sm5461-charger 4-0063, aw882xx_smartpa 5-0034 — and every unidentified address printed as an unidentified seat). Camera: four logical cameras' characteristics seated (back main 12.5 MP 4080×3060 f/1.8 OIS; front 12.8 MP; back ultrawide 5 MP; front aux 9.5 MP; Camera2 LIMITED) — the app names no CIS models, so the A16's camera sensor identities remain NOT DETERMINED, now bounded by characteristics. Fingerprint: the app reports the name ec618 (app-reported tier, no vendor expansion printed; the tree's GW3x board seat stands as printed). Input layer: sec_touchscreen (touch 2340x1080) over the focaltech_ts driver seat. GPS S.LSI K056; battery power profile 4860 mAh / nominal 5000 mAh** | A future house part: the platform layer carries; the device layer is authored here when the road reaches it. **Consequence of the device evidence: the A16's flagship touch module is a NEW HDEV seat — FocalTech over I2C — not yet written; strike 2's Novatek module stands as the A14-family flagship.** |
| 8 | **Flash tool + ARMv22X benches** | EXISTING — in the house's samsungknoxxxedtf-out repo; the desk ran its four batteries 2026-12-07: 76 checks, 76 passed | The tool is verified as a software battery. Nothing in this ledger aims it at the locked unit; the standing fence (no boot-chain bypass, no Samsung key material) stands untouched. |

## Reading of the ledger

- **Built:** Resonantia through Stage D (unsealed); the PQPE core;
  the flash tool's batteries; the Vulkan bench; **the HVK driver
  layer's first strike (2026-12-07, in-chamber, aarch64 artifact
  bloomed out)**; **the HDEV device layer (strike 2, 2026-12-07,
  in-chamber: ten modules, batteries 82/82, AArch64 `libhdev.so`
  bloomed out) — protocol law at the interfaces, executors
  empty**.
- **Chartered:** the Amoral Agent; the vendor layer's premise —
  its authorship now begun (row 1).
- **Blocked:** the kernel — at the checkpoint, by the checkpoint's
  own terms, until the founder's explicit word. **Amended
  2026-12-07:** the founder's word came as architecture — the
  virtio quarantine road — and under it the kernel stands cloned,
  counted, and searched in-chamber; its BUILD is not yet
  attempted, and the checkpoint stands on the desk itself.
- **Not started:** the a16x device tree (strike 2's inventory
  found no A16 evidence in the trees to start it from;
  **amended 2026-12-07: the founder's unit has since testified
  by Device Info HW — the first A16-native seats stand named by
  device evidence in row 7, the tree itself still unbuilt**);
  the HDEV FocalTech touch seat for the A16 (named by device
  evidence 2026-12-07, not yet written); the
  HVK GPU executor (empty seat, named in the code); the HDEV
  bus executors (empty seats, named in the code, one per
  module).

The ledger is amended as parts move; a part's prior state is
marked, never vanished.

---

## Plates annex — the design layer these parts answer to

On 2026-12-07 the founder handed over ten firmware plates
("These are relevant to the firmware i believe"). They are seated
byte-identical, with a full index, at the Enclave goal's exhibit
seat: `~/workspace/goals/pentest-sovereign-enclave/files/plates/`
(`PLATES-INDEX.md`). The plates are the **design layer**; this
ledger's parts are the work that answers to it:

- **Plate I — 13 Node Trivne Circuit** ↔ the whole ledger: every
  part is a node of the circuit, E13 Anchor (PQPE Root) at its
  centre.
- **Plate II — HAL Telemetry Filter + Mali Cross-Platform
  Driver** ↔ rows 1–2: the house vendor layer and the Vulkan
  driver work answer to its stack (HAL filter above, PanVK core,
  gralloc/DRM shims, Mali-G68 MP2 below), and its telemetry rule
  is the house telemetry rule.
- **Plate III — UEFI Shim Boot Chain + SIM vs REAL Proof** ↔ the
  boot design behind rows 5–6: EDK2 shim, ML-DSA constitution
  signature check, Device Care Gate, Enclave boot — and the
  SIM/REAL distinction the design itself draws (simulation
  validates logic, explicitly non-physical; real mode is reserved
  for hardware verification).
- **Plate IV — 49 to 4 CA Collapse** ↔ the trust posture behind
  row 5: 49 vendor/carrier/store keyrings collapsed through the
  Device Care Gate Filters to four roots, the PQPE Root first.
- **The CLEO dial plate and clock face** ↔ the Doctrine clock
  record the house dates by; **the TVRRIS VERITATIS seal** ↔ the
  verification furniture (AVBVS · VESTIGATOR · TABVLA); **the
  Wandenreich plate** (held in two copies, not byte-identical) ↔
  the Enclave/QIRA design surface; **the quantum card** ↔ the
  post-quantum posture at emblem tier only.

Standing, printed with the annex as it stands in the index: the
plates are design exhibits — no plate is a build, a run, or proof
of anything beyond its own design content, and a plate's printed
self-verdicts ("SIMULATION COMPLETE", "RUNNING PID 70421") are
ink, weighed as design content only.

---

Colophon: authored by the desk under the reshaped resumption of
2026-12-07. States of record are as of this seating; each rests on
the house record named in its row.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR, All
Rights Reserved, Without Prejudice. Right of claim hereby reserved
and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
