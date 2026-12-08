```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# Device-Driver Inventory — the s5e8535 family set

**Struck in-chamber from the trees, 2026-12-07 (strike 2 of the
virtio quarantine road). Every part is cited to its tree
coordinate; where the tree is silent, NOT DETERMINED BY TREE
stands at the coordinate. Nothing here is imported from the
web, from memory, or from another device.**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

## Method

The inventory ran inside the quarantine guest over the guest's
own copies of the five trees (`guest-inventory.py`, single
pass): board DTS files for the family
(`arch/arm64/boot/dts/samsung/a14x/a14x_eur_open_w00_r00..r06.dts`,
the ERD boards, `s5e8535.dts`), their device-node blocks, the
kernel's driver directories, a full compatible census of
`a14x_eur_open_w00_r04.dts`, and targeted reads of the driver
seats named below. The raw inventory bloomed out hashed
(`results/inventory.txt`, manifest part 1: 2/2 verified) and
this document is authored from it.

## The set

### 1. Touchscreen — three sources under one glass, plus the ERD seat

| Source | Part | Coordinate |
|---|---|---|
| Primary | **Novatek NT36672A** TDDI, SPI CS0 @ 9.6 MHz (`spi-max-frequency <0x927c00>`), resolution 1080×2408 (`novatek,resolution <0x438 0x968>`), fw `nt36672_a14x_tianma.bin` (Tianma) + `nt36672_a14x_2ndbr_tianma.bin` | DTS `novatek@0`, compatible `nvt_ts_spi`, in every a14x revision; driver `drivers/input/touchscreen/novatek/nt36523_spi/` (`nt36xxx.c/.h`, `nt36xxx_mem_map.h`) |
| Second (r01+) | **Ilitek ILI9881x** family, member ILI7807, SPI CS2 @ 9.6 MHz, fw `ili7807_a14x.bin` | DTS `ilitek@2`, compatible `ilitek,ili9881x-spi`; driver `drivers/input/touchscreen/ilitek/ili9881x/` |
| Third | **OmniVision TCM** (TD4150), SPI | DTS census compatible `ovt_tcm_spi` (r04); driver `drivers/input/touchscreen/ovt/td4150_spi/` |
| ERD board | Samsung **sec_ts**, I2C 0x48, `sec,max_coords <0xfff 0xfff>` | ERD DTS `touchscreen@48`, compatible `sec,sec_ts`; driver `drivers/input/touchscreen/sec_ts/` (+ `sec_input/`) |

NT36672A protocol surface extracted from the tree's driver:
SPI framing (write = addr | 0x80, read = addr & 0x7F, one dummy
byte); `SWRST_N8_ADDR 0x3F0FE` and `SPI_RD_FAST_ADDR 0x3F310`
(DTS); memory map — EVENT_BUF 0x21C00, CHIP_VER_TRIM 0x3F004,
BOOT_RDY 0x3F10D; identity {0x0C, –, –, 0x72, 0x66, 0x03} mask
{1,0,0,1,1,1}, hw_crc = 1; event read 108+1 bytes, checksum =
two's-complement sum of bytes [1..64] against byte [65];
6-byte packed point records (status:3 | id:5, x[11:4], y[11:4],
y[3:0] | x[3:0], w_major, pressure), ≤ 10 fingers, w_minor at
frame bytes [99+i]; host commands DEEP_SLEEP 0x11, LPWG 0x13,
proximity 0x85/0x86, glove 0xB1/0xB2, freq-hop 0x65/0x66.

### 2. Display panel

Samsung MCD panel framework — DTS `drmpanel`, compatible
`samsung,mcd-panel-samsung-drv`, lines reset/enable/blen/vsp/
vsn by name; `panel_drv` overlay with per-panel power control
(`td4160_a14x_00_power_ctrl`, actions iovcc-on/off and kin).
Panels: **NT36672C** TDDI (`drivers/gpu/drm/samsung/panel/
tft_common/nt36672c_a14x_01.c`) and **ILI9881C**
(`drivers/gpu/drm/panel/panel-ilitek-ili9881c.c`; also
`panel-novatek-nt36672a.c` in the upstream panel dir). Display
and touch are one TDDI piece of glass under two contracts.

### 3. Audio

Codec **Realtek RT5691** (DTS `realtek,rt5691`; machine
`samsung,exynos8535-rt5691`; driver `sound/soc/codecs/rt5691.c`)
over the Samsung ABOX subsystem. Smart-PA seat **Awinic
AW882xx** (`awinic,aw882xx_smartpa` in the family's board
files; `sound/soc/codecs/aw882xx/`). **Cirrus CS35L41** stands
in the tree (`sound/soc/codecs/cs35l41*`); its board seat in
this family is NOT DETERMINED BY TREE at the a14x r04
coordinate.

### 4. Sensors

**Samsung SHUB sensor hub** — DTS node compatible `shub` with
seven `samsung,sensor-module` children; stack at
`drivers/sensorhub/` (LSI backend `shub_lsi`), sensor types
named by its `sensor/` directory: accelerometer, gyroscope,
magnetometer, light, proximity, pressure, plus orientation /
step / motion / thermistor seats. **The physical sensor
silicon sits behind the hub processor and is NOT DETERMINED
BY TREE** — the tree names the hub and the types, not the
accelerometer or gyroscope parts.

### 5. Camera / ISP

Exynos IS (`samsung,exynos-is-*`, camif family). CIS seats in
the r04 census: **JN1** (main), **3L6**, **HI1336**, **GC02M1**,
**GC02M2** (macro), **SC201** (macro); actuator **GT9778**;
EEPROM companions (rear, rear4, front OTP).

### 6. Fingerprint

Driver stack present: `drivers/fingerprint/` — Samsung common
framework (`fingerprint_common*.c`, `fingerprint_sysfs.c`) and
the **GW3x SPI** seat (`gw3x_common.c`, `gw3x_spidev.c`).
**No fingerprint board node stands in the a14x DTS files read:
the board seat is NOT DETERMINED BY TREE.**

### 7. NFC

**NXP PN547**, I2C 0x2B — DTS `pn547@2B` (board revisions r02
and later), lines ven/firm/irq/clk_req by name, `ap_vendor
"slsi"`, `nfc_pvdd` supply; driver `drivers/nfc/pn547.c`
(SET_PWR ioctl, magic 0xE9: 0 off, 1 on, 2 firmware download;
mode switch MODE_POWER_OFF / _ON / _FW_DWNLD_WITH_VEN /
_POWER_RESET and kin; CORE_RESET_NTF patterns in pn547.h).
Also in tree: `drivers/nfc/nxp-nci/`, `drivers/nfc/s3fwrn5/`
(Samsung S3FWRN5) — board seats for those two NOT DETERMINED
BY TREE in the a14x files read. ERD board: `sec-nfc` @ 0x27.

### 8. Power / charging

Per strike 1's completed mapping and the r04 census: PMIC
**Silicon Mitus SM5714** MFD (`siliconmitus,sm5714mfd`;
charger `samsung,sm5714-charger`, `sm5714-usbpd`, fled);
**S2MF301** family at other revisions (charger, fuelgauge,
usbpd); battery seats `samsung,s2m-battery`,
`samsung,sec-battery`; USB-C `samsung,ifconn`; MFDs
`samsung,s2mpu15mfd`, `samsung,s2mpa05mfd`. Kernel seats:
`drivers/power/supply/`, `drivers/battery/{charger,common,
core,fuelgauge}/`; named parts `sec_battery.c`, SM5714
fuelgauge, S2MF301 charger/fuelgauge (strike 1, §V).

### 9. Modem

**Exynos CP** (Shannon) — DTS `samsung,exynos-cp` with
`samsung,exynos-cp-shmem` and `samsung,exynos-cp-mailbox`
(shared memory + doorbell); beside it `samsung,exynos-dit`
and `samsung,exynos-gnss(-mailbox)`. Connectivity (WiFi/BT)
stack at `drivers/misc/samsung/scsc*` — a separate seat from
the CP, named here so the two are never merged.

## The A16 delta

**NOT DETERMINED BY TREE — at every coordinate.** The probe
found: no a16x board DTS in the kernel tree; no A16 name
evidence (a16x / S166 / A166) in either device tree. The trees
are the Galaxy A14 5G family seat (A146B); the device of
record (Galaxy A16 5G, SM-S166V) shares the s5e8535 platform,
and every A16-specific part assignment beyond that platform
stands undetermined until evidence — an a16x tree, a board
file, a founder ruling — seats it. Nothing in this inventory
is silently carried from A14 to A16.

---

Colophon: struck by the desk in the chamber under the
founder's direction of 2026-12-07 17:03 EST. The inventory's
raw form is `results/inventory.txt` beside this document.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
