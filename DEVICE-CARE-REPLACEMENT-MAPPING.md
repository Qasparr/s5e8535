```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# Device Care Replacement Mapping

**The s5e8535 seat's first work package: every Device Care function
surface mapped to its replacement route — or printed NOT FOUND**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in 15° 36' Sagittarius (255° 36' ecliptical), Luna in 0° 57'
Sagittarius (240° 57' ecliptical), dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

## 0. What this mapping is, and its limits printed on its face

The founder's order, from the Grok thread and adopted by the
resumption: the **Amoral Agent** replaces Samsung's Device Care as
the device-care app, its backend the house's own native layer, so
that every Device Care function — battery health, storage,
security, and the rest — is served by the house's app, with **no
Samsung code in the final build**.

This mapping is built **only from the reads in hand**: the four
small upstream trees pinned in this repo, searched by name before
the execution-risk checkpoint halted processing inside the cloned
trees. Every row is tiered:

- **FOUND IN READS** — a surface actually seen in the searched
  trees, named at its path.
- **HOUSE ROUTE** — the replacement route from the house's own
  knowledge: the weighed Amoral Agent charter and stock Android's
  public surfaces. A route is a design seat, not a build.
- **NOT YET SEARCHED** — ground the reads in hand do not reach.
  The kernel tree is uncloned and unsearched entire; the deep
  search of the cloned trees awaits the founder's explicit word on
  processing them. Nothing in this tier is invented to fill a row.

Two findings govern the whole table:

1. **Device Care itself is not in these trees.** Name searches
   over the four small trees for Device Care, Smart Manager,
   `com.samsung.android.sm`, and device-maintenance terms returned
   **zero hits**. Device Care is Samsung's closed-source app; the
   public trees carry the *platform surfaces* it rides on, not the
   app. That is the expected shape — the replacement is authored,
   not found. (Grok's report of "13 files, 5 locations, 9
   references" for Device Care in the cloned trees parts from the
   desk's reads: in the trees the desk searched, the count is
   zero.)
2. **The one Device-Care-adjacent name in the reads** is a single
   `sdhms` service reference in the common tree's
   `configs/init/init.s5e8535.rc` — a service declaration, not an
   implementation. It is seated under Diagnostics below, at its
   true weight.

And one limit governs every HOUSE ROUTE row: a normal app cannot
reach a privileged system app's deep functions. On the stock
device, the Amoral Agent covers what Android's public surfaces
expose; the full replacement rides the house platform build — the
Tier 2 road of the firmware concept — where the Agent holds
platform privilege. The mapping prints both reaches per row rather
than promise one.

## 1. The mapping

### 1.1 Battery health

- **FOUND IN READS:** `sepolicy/vendor/hal_health_default.te`
  (health HAL policy) in the common tree's sepolicy;
  `android_device_samsung_a14x/power_profile.xml` (the platform's
  own power profile — the basis battery accounting stands on).
- **HOUSE ROUTE:** the Agent reads battery health through the
  platform Health HAL and Android's public BatteryManager surface
  (health, charge counter, capacity) — on the house platform, the
  Health HAL is served under house sepolicy written from the
  reference policy's shape, not Samsung's app.
- **NOT YET SEARCHED:** kernel power-supply and fuel-gauge driver
  specifics — kernel tree unsearched.

### 1.2 Storage

- **FOUND IN READS:** no storage-care surface found by name in the
  searched trees.
- **HOUSE ROUTE:** storage accounting and cleanup through
  StorageManager / StorageStatsManager public surfaces (per-app
  and per-volume accounting is stock Android, not Samsung); on the
  house platform the same surfaces hold platform privilege.
- **NOT YET SEARCHED:** kernel filesystem layer — kernel tree
  unsearched.

### 1.3 Security

- **FOUND IN READS:** no Device Care security surface found by
  name; the common tree's `sepolicy/vendor/` directory is where
  the platform's policy surfaces live (the health, power, and
  charger policies named in this mapping stand there).
- **HOUSE ROUTE:** the house's security seat is the PQVTPM pattern
  of record — identity and attestation through the Android
  Keystore API over the hardware TEE, the PQPE NDK as backend —
  not a scan-and-score clone of Device Care's security page. The
  weighed charter's Amoral Agent design carries this seat: the
  Agent surrounds the backend and passes sealed payloads through
  uncut.
- **NOT YET SEARCHED:** kernel security modules and the full
  sepolicy body — kernel tree unsearched; the sepolicy directory
  read only as far as the named surfaces above.

### 1.4 Memory

- **FOUND IN READS:** no memory-care surface found by name in the
  searched trees.
- **HOUSE ROUTE:** memory accounting through ActivityManager and
  the public Debug memory surfaces; the "optimise" action of
  Device Care is, at public reach, cache trimming via stock
  Android's own mechanisms — the house app asks the platform, it
  does not carry Samsung's cleaner.
- **NOT YET SEARCHED:** kernel memory management (zram, LMK
  tuning) — kernel tree unsearched.

### 1.5 Diagnostics

- **FOUND IN READS:** one `sdhms` service reference in
  `android_device_samsung_s5e8535-common/configs/init/init.s5e8535.rc`
  — the only Device-Care-adjacent name in the reads; a declaration
  in an init script, seated at that weight and no more.
- **HOUSE ROUTE:** the Agent's diagnostics are its own: health,
  power, and thermal readings gathered from the HAL surfaces named
  in §1.1 and §1.6, presented by the Agent; no Samsung diagnostic
  daemon is replaced part-for-part because none stands in the
  public record to replace.
- **NOT YET SEARCHED:** kernel tracing and vendor diagnostic
  hooks — kernel tree unsearched.

### 1.6 Battery stats & power

- **FOUND IN READS:** `power_profile.xml` (a14x tree) — the
  platform power profile battery stats are computed from;
  `sepolicy/vendor/hal_power_default.te` (power HAL policy) and
  `sepolicy/vendor/charger_vendor.te` (charger policy) in the
  common tree; `configs/thermal/thermal_info_config.json` (the
  platform thermal configuration); the common tree's
  `vintf/manifest.xml` (the HAL manifest these services declare
  themselves in).
- **HOUSE ROUTE:** battery statistics through BatteryManager
  counters and the platform's batterystats service (stock
  Android); on the house platform, the power and health HALs are
  declared in a house-written VINTF manifest modelled on the
  reference manifest's shape.
- **NOT YET SEARCHED:** kernel power drivers — kernel tree
  unsearched.

## 2. Tally

Six function surfaces mapped:

| Surface | Found in reads | House route | Kernel column |
|---|---|---|---|
| Battery health | Yes — HAL policy + power profile | Yes | Not yet searched |
| Storage | No surface found | Yes | Not yet searched |
| Security | No surface found by name | Yes — PQVTPM / PQPE seat | Not yet searched |
| Memory | No surface found | Yes | Not yet searched |
| Diagnostics | One service reference only | Yes | Not yet searched |
| Battery stats & power | Yes — profile, HAL + charger policy, thermal config, VINTF | Yes | Not yet searched |

- **FOUND IN READS:** 3 of 6 surfaces carry a found platform
  surface (battery health; battery stats & power; diagnostics at
  reference weight only).
- **HOUSE ROUTE:** 6 of 6 surfaces carry a seated replacement
  route from the house's own knowledge.
- **NOT YET SEARCHED:** the kernel column entire — 6 of 6 rows —
  plus every part of the cloned trees the pre-checkpoint reads did
  not reach. The completed mapping, when the founder's word lifts
  the checkpoint, is this document's second seating, and the
  partings between the two seatings will be printed, not merged.

## 3. Four elements

- **Inputs:** the pre-checkpoint reads of the four pinned trees;
  the weighed Amoral Agent charter; stock Android's public surface
  of record; the PQVTPM pattern.
- **Processes:** name-search the reads; tier every row; print the
  limits on the face.
- **Outputs:** this mapping — the build specification's first
  layer for the Amoral Agent on the s5e8535 seat.
- **Tolerances:** no row beyond the reads in hand; a route is
  never printed as a build; NOT FOUND prints where NOT FOUND is
  the finding.

---

Colophon: authored by the desk under the reshaped resumption of
2026-12-07 — house-authored work only; no operation was performed
inside the cloned trees in the making of this mapping.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR, All
Rights Reserved, Without Prejudice. Right of claim hereby reserved
and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
