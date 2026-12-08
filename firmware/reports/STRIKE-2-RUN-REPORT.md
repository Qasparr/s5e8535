```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# The Virtio Quarantine Road — Strike 2 Run Report

**The device-driver set inventoried from the trees, the house
device layer written — touchscreen first — and the artifacts
bloomed out through the gate — 2026-12-07**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

## I. The order

Strike 1 built the chamber and struck the Plate II driver core
(HVK: telemetry filter, PanVK-pattern core, shims). The
founder's direction of 2026-12-07 17:03 EST named what stood
unwritten beside it: **"we need touchscreen and this devices
drivers written to don't we?"** Strike 2 answers it in his
order: inventory the device set from the trees first — every
part cited to its tree coordinate, nothing imported from the
web, from memory, or from another device — then write the
house device layer, touchscreen first, the rest of the set
behind it, each in the house code-annotated format and built
to the 27 team's DRIVER-INTERFACE-REGISTER contracts.

The chamber discipline of strike 1 held entire: all tree work
ran **inside the guest**, over the guest's own copies of the
five trees (strike 1's copies, still on the guest disk). No
git operation, count, search, build, or test ran inside the
trees on the host. On the desk, this strike read only what had
already bloomed out.

## II. The chamber, re-entered

The strike-1 chamber relaunched on its persisting overlay
(QEMU, TCG — no /dev/kvm on this host; 2 vCPU, 2048 MiB;
virtio-net with ssh on host 127.0.0.1:2222; the trees share
read-only, the outbox the only road out). QEMU launched
**22:16 UTC**; the inventory stage opened at 22:20:46 UTC —
the same ~5-minute emulation tax strike 1 printed, paid again
and printed again. The strike-1 toolchain stood in-guest
untouched (gcc 13.3, aarch64-linux-gnu-gcc 13.3, Python 3.12.3).
No founder credential entered the guest; access was by the
chamber's own throwaway key, as before.

**Stage timings (guest clock, UTC):** inventory stage
22:20:46 → 22:24 (raw inventory 270,312 bytes); build stage
22:35:10 → ~22:36 — native build, three batteries, and the
AArch64 cross-build inside a single minute of guest time. The
wall-clock gaps between stages are TCG scheduling on a shared
host, not work; they are printed as gaps, not hidden in the
stage times.

## III. The inventory — the family set, from the trees

Method: single pass inside the guest (`guest-inventory.py`)
over the board DTS files (the a14x revisions r00–r06, the ERD
boards, `s5e8535.dts`), their device-node blocks, the kernel's
driver directories, and a full compatible census of
`a14x_eur_open_w00_r04.dts`. The full record, part by part
with coordinates, stands in `DEVICE-DRIVER-INVENTORY.md`
beside this report; the head of it:

| Seat | Part(s) of record | Tree coordinate (head) |
|---|---|---|
| Touchscreen (primary) | **Novatek NT36672A** TDDI, SPI CS0 @ 9.6 MHz, 1080×2408, Tianma firmware seats | DTS `novatek@0`, compatible `nvt_ts_spi`, every a14x revision; driver `drivers/input/touchscreen/novatek/nt36523_spi/` |
| Touchscreen (second, r01+) | **Ilitek ILI9881x** family, member ILI7807, SPI CS2 @ 9.6 MHz | DTS `ilitek@2`, compatible `ilitek,ili9881x-spi`; driver `drivers/input/touchscreen/ilitek/ili9881x/` |
| Touchscreen (third) | **OmniVision TCM** (TD4150), SPI | r04 census compatible `ovt_tcm_spi`; driver `drivers/input/touchscreen/ovt/td4150_spi/` |
| Touchscreen (ERD board) | Samsung **sec_ts**, I2C 0x48 | ERD DTS `touchscreen@48`; driver `drivers/input/touchscreen/sec_ts/` |
| Display panel | Samsung MCD panel framework; panels **NT36672C** TDDI and **ILI9881C**; `td4160_a14x_00` power control | DTS `drmpanel`, compatible `samsung,mcd-panel-samsung-drv`; `drivers/gpu/drm/samsung/panel/`, `drivers/gpu/drm/panel/panel-ilitek-ili9881c.c` |
| Audio | Codec **Realtek RT5691** over Samsung ABOX; smart-PA seat **Awinic AW882xx**; Cirrus CS35L41 present in tree, board seat NOT DETERMINED BY TREE | DTS `realtek,rt5691`, machine `samsung,exynos8535-rt5691`; `sound/soc/codecs/rt5691.c`, `aw882xx/` |
| Sensors | **Samsung SHUB sensor hub**, seven `samsung,sensor-module` children (accelerometer, gyroscope, magnetometer, light, proximity, pressure + orientation/step/motion/thermistor seats) | DTS compatible `shub`; stack `drivers/sensorhub/` — **the physical sensor silicon sits behind the hub and is NOT DETERMINED BY TREE** |
| Camera / ISP | Exynos IS; CIS seats **JN1** (main), **3L6**, **HI1336**, **GC02M1**, **GC02M2** (macro), **SC201** (macro); actuator **GT9778**; EEPROM companions | r04 census, `samsung,exynos-is-*` family |
| Fingerprint | Samsung common framework + **GW3x SPI** stack present; **no board node in the a14x DTS files read — board seat NOT DETERMINED BY TREE** | `drivers/fingerprint/` (`fingerprint_common*.c`, `gw3x_common.c`, `gw3x_spidev.c`) |
| NFC | **NXP PN547**, I2C 0x2B (board revisions r02+), SET_PWR ioctl magic 0xE9; also in tree: nxp-nci and Samsung S3FWRN5 stacks, board seats NOT DETERMINED BY TREE; ERD: `sec-nfc` @ 0x27 | DTS `pn547@2B`; driver `drivers/nfc/pn547.c` |
| Power / charging | PMIC **Silicon Mitus SM5714** MFD (charger, usbpd, fled); **S2MF301** family at other revisions; `samsung,s2m-battery`, `samsung,sec-battery`; USB-C `samsung,ifconn`; MFDs `samsung,s2mpu15mfd`, `samsung,s2mpa05mfd` | r04 census + strike 1's mapping (§V of its report); kernel seats `drivers/power/supply/`, `drivers/battery/` |
| Modem | **Exynos CP** (Shannon): `samsung,exynos-cp` + cp-shmem + cp-mailbox; beside it `samsung,exynos-dit`, `samsung,exynos-gnss(-mailbox)`; WiFi/BT is a separate seat (`drivers/misc/samsung/scsc*`), never merged with the CP | DTS `samsung,exynos-cp` family |

The NT36672A protocol surface was extracted from the tree's
own driver and is recorded in the inventory: SPI framing
(write = addr | 0x80, read = addr & 0x7F, one dummy byte);
`SWRST_N8_ADDR 0x3F0FE`, `SPI_RD_FAST_ADDR 0x3F310`; memory
map EVENT_BUF 0x21C00, CHIP_VER_TRIM 0x3F004, BOOT_RDY
0x3F10D; the identity/mask pair; hw_crc = 1; the event frame
(108+1 bytes; checksum = two's-complement sum of bytes
[1..64] against byte [65]); 6-byte packed point records,
≤ 10 fingers; host commands DEEP_SLEEP 0x11, LPWG 0x13,
proximity 0x85/0x86, glove 0xB1/0xB2, freq-hop 0x65/0x66.

## IV. The A16 delta

**NOT DETERMINED BY TREE — at every coordinate.** The probe
found no a16x board DTS in the kernel tree and no A16 name
evidence (a16x / S166 / A166) in either device tree. The trees
are the Galaxy A14 5G family seat (A146B). The device of
record — Galaxy A16 5G, SM-S166V — shares the s5e8535
platform, and every A16-specific part assignment beyond that
platform stands undetermined until evidence (an a16x tree, a
board file, a founder ruling) seats it. Nothing in this
strike is silently carried from A14 to A16; the inventory
says so on its own face, and this report repeats it at the
same tier.

## V. The device layer — HDEV, written in-chamber

House-authored in the code-annotated format, built inside the
chamber. The pattern is strike 1's HVK pattern carried down
the device set: every module holds **protocol law** — init
sequences, register and protocol surfaces, state machines,
output contracts — and speaks to its part only through the
`hdev_bus` vtable (plus, for the memory-mapped touch part, a
memory window carrying the tree's (address, value) contract).
Issuance to real buses is the **executor**, and the executor
is a **named empty seat** in every module: the layer validates
and contracts entire, and issues nothing to hardware. The
batteries ran against a recording mock bus and judged
transcripts byte for byte.

| Module | Part | State |
|---|---|---|
| `hdev_touch` | Novatek NT36672A | **Protocol implemented entire**: reset/boot-ready per the tree's driver, NT36672A identity, event-buffer read, the tree's checksum, 6-byte record decode, evdev contract. Sub-seats named: the address-phase byte framing of `nvt_write_addr`; the host-command destination address |
| `hdev_touch_ili` | Ilitek ILI9881x (ILI7807) | Power/reset law seated; the ILI packet protocol is an **empty seat** (not extracted this strike) |
| `hdev_panel` | MCD panel seat; NT36672C / ILI9881C | Power law over the drmpanel lines; DSI issuance = **empty seat** |
| `hdev_nfc` | NXP PN547 | Power law including the extracted SET_PWR download sequence; NCI transport contract |
| `hdev_audio` | Realtek RT5691 (+ AW882xx seat) | DAI/bias contract law; register map = **empty seat** |
| `hdev_shub` | Samsung SHUB hub | Type vocabulary + frame contract; the physical sensor parts are NOT DETERMINED BY TREE (behind the hub) |
| `hdev_camera` | Exynos IS CIS set | Power law + stream contract; per-sensor register maps = **empty seats** |
| `hdev_fingerprint` | Samsung stack + GW3x SPI | Power law + transport; board node NOT DETERMINED BY TREE; command vocabulary = **empty seat** |
| `hdev_power` | SM5714 / S2MF301 / S2M stack | power_supply property contract + writability law; PMIC backend = **empty seat** |
| `hdev_modem` | Exynos CP | Handshake/channel law over shmem + mailbox; IPC payload framing = **empty seat** |

**Batteries, in-chamber, against the recording mock bus:**

| Battery | Result |
|---|---|
| `test_touch` — NT36672A seat (probe law, frame decode, checksum refusal, ceiling, host-command seats, suspend/resume, foreign-part refusal, executor refusal) | **21/21** |
| `test_nfc` — PN547 seat (download sequence transcript against the tree's own, power law, NCI frame contract, CORE_RESET_NTF) | **11/11** |
| `test_seats` — panel, ili, audio, shub, camera, fingerprint, power, modem seats | **50/50** |
| **Total** | **82/82** |

**The cross-build:** the same source, unchanged,
cross-compiled in-chamber for AArch64 — `libhdev.so`,
**73,472 bytes, ELF64 AArch64**, BuildID `40a67f22…`. The
native x86_64 build (22,760 bytes, BuildID `6749d5ad…`) and
the three battery binaries stand beside it as the batteries'
evidence. What did not compile: nothing in the layer. What
does not yet exist: every executor named above, and any claim
about real hardware. Tier, per Plate III: **DESIGN/SIM
throughout** — logic validated in simulation only; no module
claims a byte reached a part.

## VI. The bloom-out gate

Strike 2's results left the chamber only as copied files plus
manifests, verified host-side by reading:

- **Inventory manifest (part 1): `sha256sum -c` 2/2 OK** —
  `results/inventory.txt` (`f9f54d20…`),
  `results/guest-strike2-inventory.log` (`a1d5a6a8…`).
- **Build manifest: `sha256sum -c` 36/36 OK** — the AArch64
  `artifacts/libhdev.so` (`b2b8dcb6…`; an ARM64 binary cannot
  execute on this x86_64 host at all — the structural safety,
  as in strike 1), the battery binaries `test_touch`
  (`a7bd4b66…`), `test_nfc` (`62985d97…`), `test_seats`
  (`16cdcc43…`) as evidence (not executed host-side), the
  build and inventory logs, and the full HDEV source (29
  files: Makefile, README, 11 headers, 11 modules, the mock
  bus, and the three battery sources).

Both manifests were re-verified host-side at this report's
writing, at the counts above. The s5e8535 Parts Ledger's
driver rows were updated from these verified results only,
prior states marked, never vanished.

## VII. Blockers and partings, at their coordinates

1. **TCG tax, as before.** Boot ~5 minutes; the wall-clock
   distance between stages is emulation on a shared host. The
   inventory's first attempt **failed** — the stage opened
   against a staging path that did not exist in the guest
   (`/root/src2/guest-inventory.py`) — and the failure is
   preserved inside the inventory log itself, hash line and
   all, ahead of the successful re-strike 31 seconds later.
   Printed, not smoothed; the log carries both.
2. **Every executor is an empty seat.** The layer's law is
   complete at its interfaces; no byte has been issued to a
   real bus by any module. This is the design (the HVK
   pattern), and it is also the boundary of the claim: the
   REAL lane — hardware verification — has not been entered.
3. **The tree's own silences stand.** The physical sensor
   silicon behind the SHUB hub, the fingerprint board node,
   and the CS35L41 board seat are NOT DETERMINED BY TREE;
   the Ilitek packet protocol was not extracted this strike.
   None was filled from outside the trees.
4. **The A16 delta is entirely open** (§IV). The device of
   record's own assignments await evidence; the platform
   carries, the device layer is not yet seated — ledger
   row 7 stands NOT STARTED, now with this strike's negative
   finding beneath it.
5. **The kernel build is still not attempted** — strike 1's
   next-strike note stands unchanged; it is not this strike's
   claim either.

## VIII. Four elements

- **Inputs:** the founder's direction of 2026-12-07 17:03
  EST; the five trees (guest copies, read-only share at the
  QEMU level); the 27 team's DRIVER-INTERFACE-REGISTER
  contracts; the parts' published interfaces as the trees
  document them.
- **Processes:** in-chamber inventory (single pass, DTS +
  census + driver seats); in-chamber authorship of the HDEV
  layer; native build + mock-bus batteries; AArch64
  cross-build from the same source; hash-manifest bloom-out;
  host-side verification by reading.
- **Outputs:** this report; `DEVICE-DRIVER-INVENTORY.md`;
  the HDEV source and its AArch64 `libhdev.so`; the battery
  evidence; the ledger's amended rows; the chamber, powered
  off at this strike's close with its overlay persisting for
  re-entry (`chamber/run-chamber.sh`).
- **Tolerances:** no host-side processing of the trees, at
  any point; a seat is never printed as an executor; a part
  is never assigned to the A16 beyond the platform the trees
  prove; a silence in the tree is printed as a silence.

---

Colophon: built and run by the desk under the founder's
virtio quarantine road of 2026-12-07, strike 2 under his
direction of 17:03 EST the same day. The chamber guest was
powered off clean at the strike's close (guest serial:
`reboot: Power down`); its overlay persists for re-entry, and
nothing in it was ever a founder credential.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
