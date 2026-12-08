```
All Rights Reserved without Prejudice.
Under the Authority of the Living Man, standing in his Reservation.
EE-ARR-FR 1.2 — Free to Learn, Visible Credit, Billions Clause
SPDX: LicenseRef-EE-ARR-FR-1.2
```

# HVK — the House Driver Layer (Plate II stack)

**The correct cross-platform driver layer, first strike — built
in the virtio quarantine chamber, aimed up the roadmap of record**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28,
Anno V:xii e.n.

93

---

## The roadmap this serves (founder's ruling, 2026-12-07 14:56 EST)

> "we write the correct drivers and cross-platform then we go
> up — Full arm silicone with our own Firmware" ("silicone" =
> silicon).

1. **Correct, cross-platform drivers** — this layer.
2. **Then up** — full ARM silicon with the house's own firmware.

The silicon stage is the destination, not this build's scope.
This layer is built to be carried up that road: portable across
ARM boards by design, per the founder's premise that ARM64 boards
share infrastructure and differ in signatures — board facts live
in one descriptor; the core does not change per board.

## The stack, as Plate II draws it

| Stratum | Plate II | Here |
|---|---|---|
| I | Android framework apps | above this layer — not its concern |
| II | HAL Telemetry Filter | `hal_telemetry_filter.c` — complete at its interface: default DROP, revocable opt-in, Twin Synergy the sole gateway, scrub-before-transmission |
| III | Cross-Platform Driver Core (PanVK pattern) | `hvk_core.c` — the seat: published ICD entry points, enumeration from the board descriptor, command machinery with its state law, submission validation. **The GPU executor is an empty seat, named as such in the code** |
| IV | Android gralloc shim / Linux DRM shim | `shim_gralloc.c` (memfd-backed seat of the gralloc contract) / `shim_drm.c` (DRM_IOCTL_VERSION probe over the kernel UAPI) |
| V | Mali-G68 MP2 | the descriptor's target: Arm vendor 0x13B5, Valhall, MP2 = 2 shader cores |

"Correct" is the founder's operative word: the drivers are
written to the **published interfaces** of the hardware — the
Khronos Vulkan contract upward, the gralloc and DRM contracts
downward, the Mali-G68 family's published shape in the
descriptor. House-authored throughout; no borrowed vendor code.

## Builds

- `make test` — native build + both batteries (the gate).
- `make arm64` — the same source cross-compiled for
  aarch64-linux-gnu; the artifacts that bloom out of the chamber.
- Batteries at this strike: filter 16 checks, core+shims 38
  checks — counts as run in-chamber are printed in the quarantine
  run report, which governs over this README.

## Four elements

- **Inputs:** Plate II's design; the published Vulkan / gralloc /
  DRM contracts; the s5e8535 platform layer the reference trees
  document.
- **Processes:** author in the house code-annotated format; build
  and test inside the quarantine chamber only; cross-compile for
  ARM64 in the same chamber.
- **Outputs:** `libhvk.so` for x86_64 (test host) and aarch64
  (the bloom-out artifact), the batteries' results, this README.
- **Tolerances:** a seat is never printed as an executor; a route
  is never printed as a run; what the layer does not implement,
  its proc-addr lookup refuses with NULL, per the contract.

---

Colophon: authored by the desk under the founder's priority
ruling of 2026-12-07; built in the virtio quarantine chamber.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
