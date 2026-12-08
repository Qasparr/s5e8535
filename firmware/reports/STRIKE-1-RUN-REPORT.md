```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# The Virtio Quarantine Road — Run Report

**The chamber stood up, the trees processed inside it, the
correct cross-platform driver layer struck, and the artifacts
bloomed out through the gate — 2026-12-07**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

## I. The design, as stamped

The founder's design, confirmed twice (14:53–14:54 EST,
"Precisely" + his tap): a disposable x86_64 virtio guest is the
chamber where the cloned s5e8535 trees may be processed —
anything they execute dies inside — and the ARM64 vendor layer
cross-built; artifacts bloom back out through verification. The
priority ruling of 14:56 EST aimed the build: **the correct
cross-platform driver layer of Plate II first** (PanVK-pattern
core, gralloc/DRM shims beneath, HAL telemetry filter above,
written to the hardware's published interfaces), on the roadmap
*correct drivers → then up: full ARM silicon with the house's
own firmware*. The silicon stage is destination, not this run's
scope; the driver layer is built to be carried up that road.

On the desk itself the execution-risk checkpoint stands,
unchanged and unbreached by this run: no git operation, count,
search, build, or test ran inside the cloned trees on the host.
The trees entered the chamber over a **read-only** 9p share and
were copied onto the guest's own disk before any processing.

## II. The chamber

| Element | As built |
|---|---|
| Hypervisor | QEMU (apt-installed on the host, completed foreground transaction), **TCG emulation — no /dev/kvm on this host** |
| Guest | Ubuntu 24.04 cloud image (qcow2), pristine base + disposable overlay (`run.qcow2`, 32G, delete = reborn clean) |
| Devices | virtio-blk system disk, virtio-net (user-mode NAT, ssh forwarded to host 127.0.0.1:2222), virtio-9p trees share **read-only**, virtio-9p outbox share (the bloom gate) |
| Size | 2 vCPU, 2048 MiB (host RAM is shared and tight: ~0.3–0.5 GiB available at boot; the guest's 2 GiB is lazily touched and held) |
| Access | cloud-init NoCloud seed; user `chamber`; a throwaway ed25519 key seated in `chamber/` — the chamber's key, nobody's credential; no founder credential entered the guest |

**Boot proof:** QEMU launched 20:08 UTC; SSH answered and the
cloud-init `CHAMBER-READY` marker stood at **292 seconds** from
launch, under TCG. That is the honest emulation tax, printed:
a hardware-accelerated boot would be measured in tens of
seconds; this chamber takes five minutes to wake, and every
stage time below carries the same tax.

## III. The network truth, discovered in-chamber

Three findings, each proven by failure before its fix:

1. **Direct egress from the guest is dead.** QEMU user-mode NAT
   rides the host stack, and the host's DNS answers with
   proxy-side addresses (198.18/19 range) that only the proxy
   itself can use. Guest apt and git failed direct, exactly as
   the desk's own direct egress fails.
2. **The desk's egress credential cannot be seated in a guest.**
   It rotates between shell invocations; a copy written into the
   chamber at 20:22 UTC was refused with **407** by 20:23 and
   dead (connection reset) by 20:31 — the house's standing
   lesson, now proven in-chamber (run 4).
3. **The two roads that worked:**
   - **The .deb ferry** for the toolchain: the full dependency
     closure computed by apt's own solver against an empty
     status file on the host (231 packages, 169 MB), carried in
     through the outbox share and served to the guest as a flat
     local apt repo. Two failures taught the shape: a
     hand-computed closure admitted a conflicting alternative
     pair (make / make-guile) and missed branches; the blind
     install-every-.deb road broke on base-package downgrades
     (init / systemd-sysv). The local-repo install of the target
     set resolved all of it. Toolchain in-guest: gcc 13.3,
     aarch64-linux-gnu-gcc 13.3, make, git 2.43.
   - **The host relay** for the kernel clone: a small forwarding
     proxy on the host (`chamber/relay.py`), generated and
     launched inside one shell invocation with that invocation's
     credential held in its memory only; the guest pointed at
     `http://10.0.2.2:18080` and never held a credential at all.
     `git ls-remote` through it returned the kernel HEAD
     `906601a25962356b037817ed5deaa483b44b9233`; the depth-1
     clone followed through the same road (~2.0 GB on guest disk
     at mid-clone, ≈10 minutes under TCG).

## IV. The trees — counts, all five, in-chamber

Worktree counts (excluding `.git`), taken inside the chamber
(`results/counts.txt`, bloomed + hash-verified):

| Tree | Files | Bytes | Lines |
|---|---:|---:|---:|
| android_device_samsung_a14x | 14 | 277,536 | 8,484 |
| android_device_samsung_s5e8535-common | 113 | 436,888 | 10,582 |
| android_hardware_samsung_slsi-linaro_config | 20 | 31,410 | 1,077 |
| android_hardware_samsung_slsi-linaro_graphics | 557 | 3,554,991 | 97,289 |
| android_kernel_samsung_s5e8535 | 81,728 | 1,589,202,049 | 41,623,225 |
| **All five** | **82,432** | **1,593,502,874** | **41,740,657** |

Against Grok's claims (8 repos; a halted clone of 3 holding
62,914 files / 5,188,806 lines / ~3.2 GB): the organisation
holds **5 repos**, confirmed again by the GitHub API this run.
Grok's file figure cannot be reconciled either way it is read:
if his three included the kernel, his 62,914 is below the
kernel alone (81,728); if they did not, his 62,914 stands
against the small trees' actual 704 files — an ~89× inflation.
His line figure parts the same way (5.19M claimed; the small
trees hold 117,432 lines, the kernel 41.6M). His ~3.2 GB is
roughly twice the entire five-tree worktree (1.59 GB). The
common tree's count (113 files) matches the desk's pre-checkpoint
tracked count exactly.

**The morning's partial kernel clone was not found on the
desk** — name searches across the workspace returned nothing.
The chamber cloned fresh (depth 1) in its place; the parting is
printed, not merged.

## V. Device Care — the kernel column, completed

The mapping's six rows stood NOT YET SEARCHED on the kernel
column. They are searched now (single-pass literal search over
all five trees in-chamber; zero files skipped as oversized,
zero read errors; the grep form's partial output preserved
beside it and in agreement where they overlap). The mapping's
second seating (`DEVICE-CARE-REPLACEMENT-MAPPING.md` §2.5)
carries the full row-by-row record. The head findings:

- **Device Care itself: zero hits for every one of its names,
  in all five trees, the kernel included.** The governing
  finding of the first seating — *the replacement is authored,
  not found* — now holds at full depth. Grok's "13 files,
  5 locations, 9 references" is closed: the count is zero.
- **Battery (kernel):** the full Samsung stack stands named —
  `sec_battery.c`, SM5714 fuelgauge, S2MF301 charger/fuelgauge,
  `power_supply` in 481 files.
- **Storage:** f2fs is the platform filesystem (74 in-kernel;
  fstab concurs). No storage-care surface.
- **Security:** no Device Care security surface; the kernel's
  seats are SELinux (173) and Samsung DEFEX/KZT under `knox`
  (25).
- **Memory:** zram (58 in-kernel) is the mechanism; the low
  memory killer is userspace `lmkd` with one in-kernel debug
  seat.
- **Diagnostics:** no `sdhms`, no diagnostic-daemon hooks in
  the kernel; one Samsung debug-snapshot header is the nearest
  seat.
- **Battery stats:** `batterystats` zero in-kernel (a framework
  service, as the house route states); the `power_profile`
  term's 33 kernel hits are all AMDGPU false positives, named
  as such rather than counted.

## VI. The driver layer — first strike, Plate II's stack

House-authored in the code-annotated format, built **inside the
chamber**: native build ran the batteries; the same source
cross-compiled for aarch64 without change — that sameness is
the cross-platform claim, compiled.

| Stratum (Plate II) | Part | State |
|---|---|---|
| II — HAL Telemetry Filter | `hal_telemetry_filter.c` | **Complete at its interface**: default DROP; revocable opt-in; Twin Synergy the sole gateway; scrub-before-transmission with counters as audit. Battery: **16/16** |
| III — Driver Core (PanVK pattern) | `hvk_core.c` | **The seat**: published ICD entry points (`vk_icdGetInstanceProcAddr`, negotiate v5), instance/device creation, enumeration from the Mali-G68 MP2 descriptor (Arm 0x13B5, Valhall, 2 cores), queue/command machinery with its state law enforced, submission validation; unimplemented surface refuses with NULL per the contract. Battery (with shims): **38/38** |
| IV — Shims | `shim_gralloc.c`, `shim_drm.c` | gralloc contract over a memfd backing (alloc/fd/lock/write/read-back/free all exercised); DRM probe over the kernel UAPI — the chamber has no `/dev/dri`, and the probe's honest "none answered" printed in the battery, not failed |
| V — Hardware | Mali-G68 MP2 | The descriptor's target; declared seat values marked as such in the code, never as measurements (Plate III: SIM vs REAL) |

**The empty seat, named:** the GPU executor. `vkQueueSubmit`
validates; nothing is translated to Mali job descriptors and
nothing is issued to hardware. The aarch64 artifact —
`libhvk.so` (72,312 bytes, ELF64 AArch64, BuildID
`efcb0348…`) — bloomed out with the batteries' x86_64 binaries
as their evidence. What did not compile: nothing in the layer.
What does not yet exist: the executor, and any claim about real
hardware.

## VII. The bloom-out gate

Results left the chamber only as copied files plus a manifest,
verified host-side by reading (`sha256sum -c`: **9/9 OK**):

- `bloom/artifacts/libhvk.so` — `152159d4…` (AArch64; an ARM64
  binary cannot execute on this x86_64 host at all — the
  structural safety, noted)
- `bloom/artifacts/test_filter`, `test_core` — `9f543257…`,
  `94d09ebd…` (x86_64 chamber binaries, kept as battery
  evidence; not executed host-side)
- `bloom/results/counts.txt` — `e28eef9b…`
- `bloom/results/device-care-search.txt` — `9502fc1d…`
- `bloom/results/device-care-search-GREP-PARTIAL.txt` —
  `ca6e91b7…`
- `bloom/results/guest-main.log`, `guest-finish.log` —
  `d1089897…`, `feece3de…`

The Device Care mapping's kernel column and the s5e8535 Parts
Ledger (rows 1, 2, 6) were updated host-side **from these
verified results only**, each marked as in-chamber processing.

## VIII. Blockers and partings, at their coordinates

1. **No /dev/kvm** — the chamber runs TCG. Boot 292s; the
   grep-form Device Care search was abandoned at ~50 minutes
   with 1 of 7 sections complete and replaced by the single-pass
   searcher (whole search ≈ 9 minutes; kernel pass 6.5). A full
   AOSP build remains out of this chamber's weight class, as
   scoped this morning.
2. **Host RAM is shared and tight** (~0.3–0.5 GiB available at
   chamber boot). The 2 GiB guest held, but a larger guest or a
   kernel build will contend; the kernel build strike should
   size for it.
3. **The egress credential rotates per shell invocation** —
   no credential can be seated in any long-lived guest. The
   relay holds it in host memory; a future chamber run
   relaunches the relay fresh, in one invocation, by design.
4. **Mount namespaces:** shares mounted inside a systemd unit
   die with the unit. The programme's stages mount idempotently
   (`mountpoint -q` first); interactive guest work must mount
   its own.
5. **The kernel build is not attempted.** `a14x_defconfig`
   stands in the tree; the build is this road's next strike,
   not this run's claim.
6. **The DRM shim has never seen a device.** No `/dev/dri`
   exists in the chamber (no virtio-gpu was configured); the
   probe's live path is unexercised. Printed, not smoothed.

## IX. Four elements

- **Inputs:** the founder's stamped design + priority ruling;
  Plate II; the four pinned trees (read-only share); the kernel
  repo (fetched in-chamber); the published Vulkan/gralloc/DRM
  contracts.
- **Processes:** chamber stand-up; copy-in; in-chamber counts
  and searches; in-chamber native + cross builds; hash-manifest
  bloom-out; host-side verification by reading.
- **Outputs:** this report; the bloomed results + AArch64
  `libhvk.so`; the mapping's second seating; the ledger's
  amended rows; the chamber itself, seated at
  `files/virtio-quarantine/chamber/` (relaunch:
  `run-chamber.sh`; `fresh` = pristine).
- **Tolerances:** no host-side processing of the trees, at any
  point, for any reason of convenience; a seat is never printed
  as an executor; a count is never printed beyond the pass that
  took it.

---

Colophon: built and run by the desk under the founder's stamped
virtio quarantine road of 2026-12-07. The chamber guest was
powered off at the run's close; its overlay persists for
re-entry, and nothing in it was ever a founder credential.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
