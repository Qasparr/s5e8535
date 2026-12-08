# A16 DEVICE EVIDENCE — the unit testifies

**Founder-supplied device evidence, received 2026-12-07 20:05 EST.**
Source: the founder's own screenshot of **Device Info HW** running on
his Galaxy A16 5G (SM-S166V), handed to the desk in chat; image
preserved byte-identical at
`~/workspace/user/files/1796691964408_0_7e4c.jpeg`. This is the
REAL lane's first witness in the driver road: the device of record
naming its own parts, weighed here against strike 2's tree
inventory. Where the device and the trees part, both stand printed;
neither is conformed to the other.

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

93

---

## I. The transcription — exactly as the screenshot reads

| Field | As reported |
|---|---|
| Device | samsung SM-S166V |
| Model name | Galaxy A16 5G |
| Resolution | 2340x1080 |
| Platform | s5e8535 |
| Android | 16 |
| Kernel | 5.15.189-android13-3-33503169 #1 SMP PREEMPT Thu Sep 17 23:53:09 KST 2026 |
| **Touchscreen** | **focaltech_ts (i2c 3-0038)** |
| Accelerometer | LSM6DSOTR |
| Als/ps | TCS3701 / Ear |
| Magnetometer | MXG4300S |
| Gyroscope | LSM6DSOTR |
| Barometer | BMP580 |
| Charger | sm5461-charger (i2c 4-0063); sm5714 (i2c 4-0049) |
| NFC | pn547 (i2c 1-0028) |
| Audio | aw882xx_smartpa (i2c 5-0034) |

## II. The weighing against the strike-2 inventory

**(a) TOUCH — PARTS ENTIRE.** Strike 2's inventory named three
touch candidates from the trees, all SPI: Novatek NT36672A
(primary), Ilitek ILI9881x (second source), OmniVision TCM
(third) — and printed every A16-specific assignment NOT
DETERMINED BY TREE. The device answers at that coordinate: this
unit's touchscreen is **FocalTech, over I2C at bus 3, address
0x38** (`focaltech_ts`, i2c 3-0038). None of the three tree
candidates is this unit's part. The NOT DETERMINED BY TREE seat
is now answered by DEVICE EVIDENCE at the touch coordinate:
**FOCALTECH**. (Scope printed: this is the founder's unit,
SM-S166V; other A16 variants are not testified here.)

**(b) CONFIRMED seats.**
- **NFC — PN547 confirmed on device:** `pn547 (i2c 1-0028)`. The
  tree's board seat reads `pn547@2B` (I2C 0x2B, revisions r02+).
  Both stand as printed — device address 0x28, tree address
  0x2B — not conformed; the part is the same, the board
  addressing parts by 0x03 and is recorded as parting.
- **Power — SM5714 confirmed on device** (i2c 4-0049), and the
  **SM5461 charger is newly named** by the device (i2c 4-0063);
  the trees named the SM5714/S2MF301 family and did not seat an
  SM5461 line in the inventory as struck.
- **Audio — the smart-PA ambiguity resolved to Awinic:** the
  tree held an AW882xx seat beside a Cirrus CS35L41 whose board
  seat was NOT DETERMINED BY TREE. The device names
  `aw882xx_smartpa` — Awinic, on device. The RT5691 codec line
  does **not appear in this screenshot** — printed as not-shown,
  not absent; the codec seat stands on the tree's record until
  device evidence speaks to it.

**(c) SENSORS NAMED.** The tree's SHUB sensor hub hid its
physical silicon (NOT DETERMINED BY TREE, behind the hub). The
device names it in part: **LSM6DSOTR** (accelerometer +
gyroscope), **TCS3701** (ambient light / proximity, with an
"Ear" line as the app prints it), **MXG4300S** (magnetometer),
**BMP580** (barometer). The hub's children are no longer
anonymous at these four seats.

**(d) Platform and kernel.** The device reports platform
**s5e8535** and kernel **5.15.189-android13-3-33503169** — the
family seat the whole road stands on, confirmed by the unit
itself; resolution 2340x1080 and Android 16 recorded as the
unit's own lines.

## III. Consequence for the device layer

The A16's flagship touch module is a **new HDEV seat — FocalTech
over I2C — not yet written**. Strike 2's Novatek module stands
as what it always was: the A14-family flagship, written entire
from the tree's own driver. The FocalTech seat is the first
A16-native part the house has evidence to write to, and it
enters the record here, unwritten, at its coordinate.

---

## IV. Amendment 2 — the full report (2026-12-07)

**Second founder-supplied testimony, received 2026-12-07:**
the complete **Device Info HW+** export (ver 5.25.0) for the
same unit, handed to the desk as a PDF and preserved
byte-identical beside this note as
`device-info-hw-full-report.pdf` (MD5
`7fbc5fed85f77c8c0a04ed9efcc6f865`). Where the screenshot of
§I was one tab, this is the whole instrument. The new
testimony is weighed below; the screenshot's record above
stands untouched ahead of it.

**(a) GPU CONFIRMED — Mali-G68.** The SOC tab names the GPU:
**Mali-G68** (vendor ARM), OpenGL ES 3.2 on driver
`v1.r38p1-01eac0`, **Vulkan 1.3**, GPU clock **403–949 MHz**.
HVK's core seat (strike 1, row 2 of the ledger) was written
against a **Mali-G68** descriptor from the trees; the device
now confirms that GPU is its own. The core count is **not
stated by the app** — the MP2 figure stands on the tree/Plate
II record and is printed here as **not-shown by device**, not
conformed.

**(b) THE CODENAME — a16x is the unit's own name.** The SYSTEM
tab reads: Device **a16x**, Product **a16xtfn**, Board
**s5e8535**. Strike 2's inventory searched the trees for an
a16x seat and found none; the seat the trees lacked is this
unit's own device codename, testified by the unit itself.
Also seated from the same tab: **baseband and bootloader
`S166VUDSADZI2`**, build **`BP4A.251205.006`**, build
fingerprint `samsung/a16xtfn/a16x:16/BP4A.251205.006/S166VUDSADZI2:user/release-keys`,
security patch **2026-09-05**, Android 16 / **API 36**
(codename Baklava), build type user, tags release-keys.

**(c) CPU.** Exynos 1330 (platform s5e8535): **2× Cortex-A78 @
2.40 GHz + 6× Cortex-A55 @ 2.00 GHz**, 8 cores in 2 clusters,
Samsung **5LPE** (5 nm), CPU clock 533–2400 MHz, 64-bit
aarch64 / arm64-v8a; **4 GB RAM**, **UFS** flash.

**(d) SCREEN.** **1080×2340 @ 90.0 Hz**, 19.5:9, diagonal
~6.68–6.69 in (170 mm), 71×154 mm, **386 ppi**. The panel
**vendor is not named by the app** — printed not-shown; the
tree's MCD panel seat stands on the tree's record.

**(e) CAMERA — characteristics seated, identities still NOT
DETERMINED.** The CAMERA tab gives four logical cameras with
full Camera2 characteristics and names **no CIS model
anywhere**:

| Camera | Readout | Aperture | Notes as reported |
|---|---|---|---|
| 0 — BACK (main) | 12.5 MP, 4080×3060 | f/1.8 | OIS yes, flash yes, GBRG, ISO 25–3200, sensor 5.32×4.03 mm, ~1.31 µm pixels |
| 1 — FRONT | 12.8 MP, 4128×3096 | f/2.0 | GRBG, ISO 61–3200, no flash |
| 2 — BACK (ultrawide) | 5.0 MP, 2576×1932 | f/2.2 | 104.9° diagonal AoV, BGGR, ISO 50–1600 |
| 3 — FRONT (aux) | 9.5 MP, 3712×2556 | f/2.0 | GRBG, ISO 61–3200 |

Camera2 API level: **LIMITED**. Video tops at Full HD
1920×1080@30 on all four. The camera sensor **identities
remain NOT DETERMINED** — the tree's CIS set (JN1/3L6/HI1336/
GC02M1/GC02M2/SC201) is the A14 family's, and the device does
not name its own; the A16 seats are now **bounded by
characteristics** (readouts, formats, apertures above) and
stand unnamed inside those bounds.

**(f) FINGERPRINT — app-reported name `ec618`.** The GENERAL
tab's row reads "Fingerprint Other: **ec618**". Seated as an
**app-reported name, tier app-reported**: the app prints no
vendor expansion and none is guessed here. The tree's record
stands as printed beside it — the Samsung common framework
with a GW3x SPI stack whose a14x board node was NOT
DETERMINED BY TREE; which of these the device line answers
to is not stated by the app and is not conformed.

**(g) INPUT — two names at two layers.** The INPUT tab names
the input device **`sec_touchscreen`** (id 4, touch
2340x1080) — Samsung's input-layer name on device — beside
`sec_touchpad` (id 5), `gpio_keys` (id 3), and
`s2mpu15-power-keys` (id 2). Both names stand at their
layers: **`sec_touchscreen`** at the input layer,
**`focaltech_ts` (i2c 3-0038)** at the driver seat (§IIa).

**(h) THE I2C CENSUS — the A16 bus map, entire.** The DEVICES
tab enumerates 13 buses (i2c-0 … i2c-12), 29 seats. The five
named seats agree with §I; **every unidentified address is
printed as an unidentified seat, not skipped**:

| Bus | Seats as reported |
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

Five named, twenty-four unidentified — the unidentified are
the census's open seats, each awaiting its own evidence.

**(i) GPS and battery profile.** SYSTEM names the GPS seat:
**S.LSI K056** (`S.LSI,K056,SPOTNAV_4.14.17_34_3 / 2021` as
printed). BATTERY seats the **power profile 4860 mAh /
nominal profile 5000 mAh**. The same tab's level, voltage,
temperature and discharge lines are a momentary state of the
unit at export, not device data, and are **not seated**.

**(j) Not seated, by rule.** The report's WI-FI connection
block (addresses, link speed, signal) is session data, not
device identity, and is **not seated**; likewise the uptime
line. The CODECS, GL EXTENSIONS and DEVICE FEATURES lists
stand in the preserved report itself as the unit's software
surface; they are not device-identity seats and are carried
by the PDF, not re-weighed here.

---

Colophon: transcribed and weighed by the desk on receipt,
2026-12-07. The screenshot is the evidence; this note is its
seating. States it changes are amended in the s5e8535 Parts
Ledger with their prior states standing inline, marked never
vanished. Amendment 2 (§IV) seated the same day on the full
Device Info HW+ report; the report PDF stands byte-identical
beside this note, and §I–§III stand as first written.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
