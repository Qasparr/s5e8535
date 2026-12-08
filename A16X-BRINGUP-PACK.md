# A16X BRING-UP PACK — Galaxy A16 5G (SM-S166V)

**What this is:** a verified parts census for the Galaxy A16 5G, published as
bring-up raw material. No `a16x` device tree exists yet; this pack is what a
bring-up starts from — every part below was read off a retail unit, not
inferred from the A14 trees.

**Device of record:** Samsung Galaxy A16 5G, **SM-S166V** (Verizon variant) ·
device codename **a16x** · product **a16xtfn** · board **s5e8535**.

**Source of the data:** a Device Info HW+ (ver 5.25.0) full export taken from
the unit on 2026-12-07, cross-checked against the s5e8535 platform trees
where the trees speak. The full evidence note, with the weighing against the
A14-family inventory, is published on the `experimental/exynos/firmware`
branch of this repo at `firmware/reports/A16-DEVICE-EVIDENCE.md`, with the
raw export beside it (`firmware/reports/device-info-hw-full-report.pdf`).

---

## Platform

| Item | As reported by the unit |
|---|---|
| SoC | Exynos 1330 (platform **s5e8535**), Samsung 5LPE (5 nm) |
| CPU | 2× Cortex-A78 @ 2.40 GHz + 6× Cortex-A55 @ 2.00 GHz, 64-bit aarch64 |
| GPU | **Mali-G68** (ARM), OpenGL ES 3.2 (driver v1.r38p1-01eac0), **Vulkan 1.3**, clock 403–949 MHz |
| RAM / storage | 4 GB / UFS |
| Kernel | 5.15.189-android13-3-33503169 |
| Android | 16 (API 36), build BP4A.251205.006, security patch 2026-09-05 |
| Baseband / bootloader | S166VUDSADZI2 |

## Parts census

| Seat | Part | Bus / notes |
|---|---|---|
| Touchscreen | **FocalTech** (`focaltech_ts`) | I2C **3-0038**; input-layer device name `sec_touchscreen` |
| Panel | 1080×2340 @ **90 Hz**, ~6.7″, 386 ppi | vendor not reported — see open seats |
| Accelerometer + gyroscope | **LSM6DSOTR** (STMicro) | behind the Samsung SHUB sensor hub |
| Ambient light / proximity | **TCS3701** | behind SHUB |
| Magnetometer | **MXG4300S** | behind SHUB |
| Barometer | **BMP580** | behind SHUB |
| NFC | **NXP PN547** | I2C **1-0028** (note: the a14x tree seats `pn547@2B` — the A16 unit reports 0x28) |
| PMIC | **SM5714** | I2C 4-0049 |
| Charger | **SM5461** (`sm5461-charger`) | I2C 4-0063 |
| Audio smart-PA | **Awinic AW882xx** (`aw882xx_smartpa`) | I2C 5-0034 |
| Fingerprint | `ec618` (app-reported name; vendor not expanded by the app) | — |
| GPS | **S.LSI K056** | `SPOTNAV_4.14.17_34_3 / 2021` as printed |
| Battery | power profile 4860 mAh / nominal 5000 mAh | — |

The A14 trees' touch candidates (Novatek NT36672A, Ilitek ILI9881x,
OmniVision TCM — all SPI) do **not** carry over: the A16 unit's touch is
FocalTech over I2C. Anyone porting the a14x tree should treat every
A16-specific seat as unproven until checked against this census or a unit.

## I2C census — the full bus map

13 buses, 29 seats, read from the unit. Named seats in **bold**; every
unidentified address is printed as an unidentified seat — that list is the
invitation list for whoever probes next.

| Bus | Seats |
|---|---|
| i2c-0 | 0x33 unk33 |
| i2c-1 | **0x28 pn547** |
| i2c-2 | 0x29 unk29 |
| i2c-3 | **0x38 focaltech_ts** |
| i2c-4 | 0x25 unk25 · **0x49 sm5714** · **0x63 sm5461-charger** · 0x71 unk71 |
| i2c-5 | **0x34 aw882xx_smartpa** |
| i2c-6 | 0x34 unk34 |
| i2c-7 | 0x39 unk39 · 0x51 unk51 |
| i2c-8 | 0x0c unk0c · 0x50 unk50 · 0x56 unk56 |
| i2c-9 | 0x01 unk01 · 0x36 unk36 · 0x37 unk37 |
| i2c-10 | 0x10 unk10 · 0x52 unk52 |
| i2c-11 | 0x06 unk06 · 0x0a unk0a · 0x0c unk0c · 0x0e unk0e · 0x0f unk0f · 0x1f unk1f |
| i2c-12 | 0x0c unk0c · 0x0e unk0e · 0x2f unk2f |

## Camera — characteristics seated, sensor models open

The unit exposes four logical cameras (Camera2 API level **LIMITED**). The
export names **no CIS model for any of them** — sensor identity is this
pack's first open seat. What is known, by characteristics:

| Camera | Readout | Aperture | Notes |
|---|---|---|---|
| 0 — back (main) | 12.5 MP, 4080×3060 | f/1.8 | OIS, flash, GBRG, ISO 25–3200, sensor 5.32×4.03 mm, ~1.31 µm pixels |
| 1 — front | 12.8 MP, 4128×3096 | f/2.0 | GRBG, ISO 61–3200, no flash |
| 2 — back (ultrawide) | 5.0 MP, 2576×1932 | f/2.2 | 104.9° diagonal AoV, BGGR, ISO 50–1600 |
| 3 — front (aux) | 9.5 MP, 3712×2556 | f/2.0 | GRBG, ISO 61–3200 |

Video tops out at 1920×1080@30 on all four. (The a14x tree's CIS set —
JN1/3L6/HI1336/GC02M1/GC02M2/SC201 — is the A14 family's and is **not**
evidence for these seats.)

## Device Care replacement mapping

Samsung's Device Care services have no AOSP counterpart; the replacement
mapping worked out for this platform — which stock seats answer to which
Device Care functions, including the kernel column — is in
[`DEVICE-CARE-REPLACEMENT-MAPPING.md`](DEVICE-CARE-REPLACEMENT-MAPPING.md)
in this same repo.

## Open seats — printed as open

- **Camera CIS identities** (all four) — bounded by the characteristics
  above, models unknown.
- **Panel vendor** — not reported by the export.
- **Mali-G68 core count** — the app does not state it.
- **Fingerprint vendor** — `ec618` is the app-reported name only.
- **Audio codec** — the smart-PA is named (AW882xx); the export's visible
  lines do not name the codec on this unit.
- **All 24 unidentified I2C addresses** in the census table.

If you identify any of these from a unit of your own, that readout is the
next amendment this pack wants.

## Limits — printed on the pack's face

- Evidence is from **one Verizon-variant unit (SM-S166V)**. Its bootloader
  is locked; other A16 variants (SM-A166B and kin) differ in bands, unlock
  state, and possibly parts. Verify per-variant before seating any of this
  in a tree.
- The data is **device-reported** (Device Info HW+ export, 2026-12-07) and
  tree-cross-checked where the trees speak; where device and tree part
  (touch, NFC address), both are printed and neither is conformed.
- This pack offers **documentation — facts of record — freely**, under the
  repo's standing terms. No driver code is offered with it: the house
  driver layer written against this platform is contract-tier and
  EE-ARR-FR source-available, and stands in its own repo seats.
