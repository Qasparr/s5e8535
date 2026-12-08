```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# HDEV — the house device layer (strike 2)

**The device-driver set for the s5e8535 family, house-authored
in the chamber against the interfaces the trees document —
touchscreen first, then the rest of the set.**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

## The pattern

Every module holds **protocol law** — init sequences, register
and protocol surfaces, state machines, output contracts — and
speaks to its part only through the `hdev_bus` vtable (plus,
for the memory-mapped touch part, a memory window carrying the
tree's (address, value) contract). Issuance to real buses is
the **executor**, and the executor is a **named empty seat** in
every module: the layer validates and contracts entire, and
issues nothing to hardware. That is the HVK pattern of
strike 1, carried down the device set. The batteries run
against a recording mock bus and judge transcripts byte for
byte; the same source cross-compiles for AArch64 unchanged.

## The seats

| Module | Part (tree evidence) | State |
|---|---|---|
| `hdev_touch` | Novatek NT36672A TDDI, SPI @ 9.6 MHz, 1080×2408 (a14x `novatek@0`) | **Protocol implemented entire**: reset/boot-ready per nt36xxx.c, NT36672A identity, event-buffer read, the tree's checksum, 6-byte record decode, evdev contract. Sub-seat named: the address-phase byte framing of `nvt_write_addr`; host-command destination address |
| `hdev_touch_ili` | Ilitek ILI9881x (ILI7807), SPI CS2 (`ilitek@2`) | Power/reset law seated; ILI packet protocol = empty seat (not extracted this strike) |
| `hdev_panel` | Samsung MCD panel seat; NT36672C / ILI9881C panels; `td4160_a14x_00` power ctrl | Power law over the drmpanel lines; DSI issuance = empty seat |
| `hdev_nfc` | NXP PN547, I2C 0x2B (`pn547@2B`) | Power law incl. the extracted SET_PWR download sequence; NCI transport contract |
| `hdev_audio` | Realtek RT5691 (+ AW882xx PA seat; CS35L41 in tree) | DAI/bias contract law; register map = empty seat |
| `hdev_shub` | Samsung SHUB sensor hub (`shub`, 7 sensor-modules) | Type vocabulary + frame contract; physical sensor parts **NOT DETERMINED BY TREE** (they sit behind the hub) |
| `hdev_camera` | Exynos IS CIS set: JN1, 3L6, HI1336, GC02M1/2, SC201; GT9778 actuator | Power law + stream contract; per-sensor register maps = empty seats |
| `hdev_fingerprint` | Samsung fingerprint stack + GW3x SPI (`drivers/fingerprint/`) | Power law + transport; board node **NOT DETERMINED BY TREE**; command vocabulary = empty seat |
| `hdev_power` | SM5714 / S2MF301 / S2M stack (strike-1 mapping) | power_supply property contract + writability law; PMIC backend = empty seat |
| `hdev_modem` | Exynos CP (`exynos-cp` + cp-shmem + cp-mailbox) | Handshake/channel law; IPC payload framing = empty seat |

## Tiers

DESIGN/SIM throughout, per Plate III: logic validated in
simulation only. No module claims a byte reached a part, and
the A16 (SM-S166V) deltas are **NOT DETERMINED BY TREE** at
every coordinate — the trees are the A14 family seat, and no
A16 evidence stands in them (in-chamber inventory, strike 2).

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
