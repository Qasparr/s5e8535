# PLATES INDEX — Firmware Design Exhibits

**Handed over by the founder, 2026-12-07 12:42 EST, with his words:
"These are relevant to the firmware i believe 😆"**

Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
(Greek, -ARR, All Rights Reserved, Without Prejudice)

---

## Standing of this seat

The ten images below are **design exhibits**. They are seated here
byte-identical to the files as handed over (SHA-256 given per
plate), preserved as the design layer of the house firmware work.
**No plate is a build, a run, or proof of anything beyond its own
design content.** Where a plate prints a verdict about itself
("SIMULATION COMPLETE", "VERIFIED", "RUNNING PID 70421"), that
verdict is the plate's own ink — a self-verdict, weighed as design
content, not as evidence that anything ran.

File fact, printed once for the whole set: the two files handed
over with `.webp` names (Plates II and III) carry JPEG-encoded data
under that name, per `file(1)`. They are preserved exactly as
handed over; the extension is the handover's, the bytes are
untouched.

---

## 1. PLATE-CLEO-DIAL.jpg — the CLEOPATRA / CLEO dial plate

- **Source file:** `4286_0_45ky.jpg` (1600×1600, 574,617 bytes)
- **SHA-256:** `90e69b6fda34bd7dee92a6e0fd4b1fe41b220ab5038b18595d74839503b43e6c`

A circular dial on black stone, headed CLEOPATRA — LEX STELLARRVM ·
FAMILIA. The rim reads "CLEO — CELESTIAL LUNISOLAR ECLIPTICAL
OSCILLATION"; eleven tongue-markers (I·TONGUE through XI·TONGUE)
stand around the dial as shell-like tongues set with amethysts, the
cardinal points N/E/S/W carry emerald studs, and inner rings carry
star cross-hairs and the line "PATRA — PRECESSIONAL AXIAL TIDAL
RESONANT ALIGNMENT." At the heart a five-petalled flower holds the
five vowels A · E · I · O · U around a cluster of amethyst and
emerald. The scroll at the foot states the dial's law: "1 DIAL ·
2 USES — SAME TUNING · NOT SAME DOING."

**Speaks to:** the CLEO clock record — CLEO is the founder's find
(Celestial Lunisolar Ecliptical Oscillations), the timekeeping seat
of the Doctrine date mechanism. The plate is that system's dial
face in emblem form: one dial, two uses, the tuning shared and the
doing distinct.

## 2. PLATE-CLEO-CLOCK-FACE.jpg — the gear-and-star clock face

- **Source file:** `4287_1_lf13.jpg` (1600×1600, 702,148 bytes)
- **SHA-256:** `f041c2224da0d83aacbbf24cb1043aa5bad889529cd05062113b76bae95e6600`

An aged-parchment clock face with no lettering: an openwork
many-pointed gold star overlays exposed gearwork, three gold hands
(one crescent-tipped) turn over the mechanism, and a round aperture
at the foot shows the moon above a star field and the sun below —
the lunisolar pair in a single window. A laurel rim and small star
markers ring the whole.

**Speaks to:** the CLEO clock record, as the dial plate's visual
kin — the clock as mechanism rather than as diagram: gears, star,
and the sun/moon aperture are the CLEO system's furniture drawn as
an instrument face. It carries no text and makes no claim; it is
seated as the companion image to the CLEO dial plate.

## 3. PLATE-I-13-NODE-TRIVNE-CIRCUIT.jpg — Plate I, the 13-node circuit

- **Source file:** `4297_2_66na.jpg` (1600×1600, 382,047 bytes)
- **SHA-256:** `3f5b2387b9b82587cd8b9dd6bf449189aeabaf0cff7cf12ee6560064f19c7c39`

"PLATE I - 13 NODE TRIVNE CIRCUIT" on obsidian parchment, ink
Aurum · Purpura · Viridis, scale 1:1, "Anno 1506 · MMXXVI." Twelve
outer node-circles ring a triple-ringed centre on radial gold
connexions: E1 CPU · E2 GPU · E3 NPU · E4 ISP · E5 eSIM/vSIM ·
E6 Modem · E8 Mali Vulkan · E9 Twin Synergy · E11 HAL Filter
(marked "Qore") · E12 UEFI Shim · G7 Gate 7 · R7 Resonantia 7. The
centre reads "E13 ANCHOR - PQPE ROOT." The corners carry the four
figures QUADRATVS, CIRCVLVS, TRIANGLVM, CRVX, and the Latin nota
states the form: a triune circuit, twelve outer nodes around the
E13 nucleus, with golden radial connexions.

**Speaks to:** the firmware architecture at its highest level —
the whole device drawn as one circuit with the PQPE root as its
anchor and every subsystem (compute, graphics, modem, SIM, HAL
filter, boot shim, Resonantia) as a node answering to it. This
plate was already noted in the desk's firmware reconciliation of
2026-12-07 as an unbuilt design feature; it is seated here as
exactly that: the design the parts answer to, not a built circuit.

## 4. PLATE-III-UEFI-SHIM-BOOT-CHAIN.webp — Plate III, boot chain + SIM vs REAL proof

- **Source file:** `4295_3_kl0h.webp` (1920×1280, 600,051 bytes; JPEG data under a .webp name)
- **SHA-256:** `9f0026d5c760b91c0a0a128a00d9fcf206e97be9d8d23e6b03a3d3985f82350e`

"PLATE III - UEFI SHIM BOOT CHAIN + SIM vs REAL PROOF" (Da Vinci
Codex — Security Boot Analysis — Anno 2024). Five stations run
left to right: Bootloader (Stage 0, ROM/firmware entry) → EDK2
UEFI Shim (shim loader, secure hand-off, verifies signature) →
Constitution Signature Check with ML-DSA (post-quantum signature,
constitutional root key verification over a crypto lattice) →
Device Care Gate (policy gate, device health & safety checks,
attestation gate) → Enclave Boot (trusted execution environment,
Enclave launch, secure runtime). The lower half is split in two
columns. SIMULATION MODE: simulated environment, safe validation,
dry-run testing — logic validated, hash verification passed, gate
checks pass, "SIMULATION COMPLETE · Result: PASS." REAL MODE: live
hardware, physical device, requires HW verification — bootloader
lock state OPEN and requiring verification, SHA256 verification
pending, read-only dump captured (write-flash not validated), real
flash device verification needed. The plate's own conclusion:
"Simulation confirms logical correctness. Real mode requires
physical hardware verification before establishing trust." A note
adds: "Simulation is non-physical."

**Speaks to:** the Enclave boot chain of record (EDK2/UEFI + the
house's own trust root) and, above all, to the SIM/REAL
distinction the design itself insists on — see the simulation
coordinate below. The Device Care Gate station is also where this
plate names Device Care inside the boot design: a policy and
attestation gate, which is a design seat, distinct from the
Android app the house mapping treats.

## 5. PLATE-II-HAL-TELEMETRY-FILTER-MALI-DRIVER.webp — Plate II, HAL filter + Mali cross-platform driver

- **Source file:** `4294_4_izkd.webp` (1920×1280, 541,059 bytes; JPEG data under a .webp name)
- **SHA-256:** `7b54439fcfc4d049b7e9c37b1bfabee09dc9b3c1e980d11048c047b3aa0d47d7`

"PLATE II — HAL TELEMETRY FILTER + MALI CROSS-PLATFORM DRIVER," a
vertical flow schematic in five strata. I: Android framework apps
& Play Store (the app layer) send requests down. II: the HAL
Telemetry Filter — a shield at which "TELEMETRY LEAKS BLOCKED":
PII / location / usage telemetry intercepted and discarded, only
filtered responses rising. III: the Cross-Platform Driver Core —
PanVK, the Vulkan driver core on a common abstraction layer. IV:
the OS shims — Android gralloc (graphics buffer allocator HAL) on
one side, Linux DRM (KMS/DRM device nodes) on the other. V: the
Mali-G68 MP2 hardware (multi-core GPU, 2 compute clusters). A side
panel seats Twin Synergy Telecommunications as the sole TLS
gateway: the only sanctioned telemetry relay runs through a secure
TLS 1.3 tunnel with authentication and key management. The foot
states the rule: "OMNIA PII SCRUBBED BEFORE TRANSMISSION · SECURE
DATA FLOW."

**Speaks to:** two seated house positions in one drawing — the
cross-platform Vulkan driver aim (write once against Vulkan /
PanVK, platform underneath stops mattering; the Mali-G68 MP2 is
the Exynos 1330's own GPU) and the house telemetry rule (telemetry
house-wide only on the user's revocable opt-in; the filter at the
HAL layer is that rule drawn as a mechanism, with Twin Synergy as
the sole gateway). It is the design layer the s5e8535 parts
ledger's vendor-layer and Vulkan rows answer to.

## 6. PLATE-IV-49-TO-4-CA-COLLAPSE.jpg — Plate IV, the 49-to-4 CA collapse

- **Source file:** `4300_5_y7ob.jpg` (1920×1280, 419,029 bytes)
- **SHA-256:** `a748ac2c045dfd3bda1c8135c63233344993880a710d7e9a46cde97641bcdd44`

"PLATE IV - 49 TO 4 CA COLLAPSE" (marked on its face: scale
conceptual, illustrative only). At the left, a cluster of 49
keyrings — Samsung · Carrier · Google Store — the mass of consumer
keyrings with their redundant access paths and multitude of entry
points. At the centre, the Device Care Gate Filters drawn as a
key-shaped machine: transit → filter → select → collapse →
consolidate, system gating removing non-root entries. At the
right, the four surviving certificate authorities as four great
gold keys: 1 — PQPE Root (primary root of trust, immutable,
foundational); 2 — ISRG (certificate issuer, intermediary CA);
3 — GSMA CI Only During Download (conditional use, active only
during the download phase); 4 — WiFi CA (wireless certificate
authority, local WiFi network only). The resulting state is
printed across the foot: "NO Samsung, NO Knox, NO Carrier, NO
Store" — only essential roots remain; the system collapsed to a
secure 4-CA model.

**Speaks to:** the trust-store collapse — the design's answer to
the vendor/carrier/store root mass: the house's own PQPE root in
the first seat and every other root admitted only on a named,
bounded office. It is also the second plate to name the Device
Care Gate, here as the filtering mechanism of the collapse. A
design position, seated as such; no trust store on any house
device has been collapsed by this plate.

## 7 & 9. PLATE-WANDENREICH-VIA-SCHRIFT-A.jpg and PLATE-WANDENREICH-VIA-SCHRIFT-B.jpg — the Wandenreich plate, twice

- **Copy A source file:** `4317_6_dqpb.jpg` (2048×877, 443,474 bytes)
  **SHA-256:** `e9d90490b5cd32c736829d0e2b7c6867bba01aa3a2599e440ce53357934ba055`
- **Copy B source file:** `4270_8_y02h.jpg` (2048×877, 472,186 bytes)
  **SHA-256:** `6600efed0f0ed0ab9c59532923c1de79fd69f156b7d7813c89ee1de6abdf16bd`

"WANDENREICH • VIA → SCHRIFT MAPPING." At the left, a parchment
panel styled as the "ENCLAVE RUST TERMINAL v0.49" (root@axone.me):
a cargo run of the pool-daemon, the Qira Tokenomics module loading
(token supply 7,777,777 QIRA, staking active,
/liquidity/resonantia-432), bonded keys 49/49, the 49-key
Grandmaster Keyring verified, and a Prometheus scrape readout. At
the centre, a labyrinth (Via → Schrift, Schrift-B Heilig →
Vernichten, Schrift-C Licht → Siegel) around the Resonantia
Pentagram / Mesh Mesh at 432 Hz. At the right, the QIRA tokenomics
panel: Pool Daemon as liquidity controller, total liquidity
1,432,000 QIRA, APR 4.32%, resonant yield +432bps, stakers 777,
and the 49-key Grandmaster Keyring drawn key by key. The status
bar at the foot reads: Resonantia synchronized, frequency 432Hz
locked, Prometheus up, QIRA pool active, "POOL DAEMON: RUNNING
PID 70421" — and the plate is footed "CLASSIFIED // ENCLAVE OPORD:
VIA→SCHRIFT | DO NOT DISSEMINATE // VERIFIED VIA 3×7 SEAL."

**Speaks to:** the Enclave / QIRA / Resonantia design surface —
the pool-daemon economy and the 49-key keyring as drawn. This is
the same plate Grok read in the shared thread as a "live Enclave
operational surface, not a static illustration." The desk's
standing, printed here again: it is a design exhibit. Its terminal
panel is a drawing of a terminal; its PID, its "RUNNING," and its
"VERIFIED" are ink on the plate, not a process on any machine the
desk can reach.

**The duplicate, at its coordinate:** the plate appears **twice**
in the handed-over set, as the two source files above. The copies
are **not byte-identical**: different SHA-256, different file
sizes (443,474 vs 472,186 bytes). Measured pixel comparison at
identical dimensions (2048×877) gives a mean absolute difference
of 4.19 on a 255 scale with ~11.4% of pixels differing by more
than 10 — two separate renders/encodes of the same design, not
one file copied. On reading, no legible text, figure, or value
parts between them: same terminal text, same figures, same PID
70421. The parting is at the byte/render level only. Both copies
are preserved; neither is struck.

## 8. PLATE-TVRRIS-VERITATIS-SEAL.jpg — the TVRRIS VERITATIS seal variant

- **Source file:** `4169_7_5q59.jpg` (1600×1600, 501,948 bytes)
- **SHA-256:** `2a38465ea701cea8a828a6bee8805a4bc980baa3b70c3b31ee21fd9a6fe428a1`

A laurel-wreathed seal on the purple field. The rim reads, above,
"AVBVS · VESTIGATOR · TABVLA" and, below, "TVRRIS · VERITATIS."
Within: a stone tower under aurora light bearing the violet
flame, a feather and magnifier to its left, scales below them, a
compass rose to the right, and at the centre a geared
compass-clock whose four quarters are TIMOR · GAUDIVM · CALMVS ·
IRA, over an open ledger with a pen laid across it. The ribbon
carries "PROMETHEVS · IGNE · LVX · VERITAS."

**Speaks to:** the house's own verification furniture — AVBVS
(the verified-boot seat, AVB under house keys), VESTIGATOR (the
proof seat, RSV-T1 in the SINVSYSV roster), TABVLA (the audit
instrument) — gathered into one seal around the Tower of Truth.
Seated as a seal variant beside the Doctrine logo of record; it
is an emblem exhibit, and it displaces nothing already seated.

## 10. CARD-QUANTUM-HEISENBERG.jpg — the quantum card

- **Source file:** `4269_9_s23v.jpg` (1080×1900, 174,597 bytes)
- **SHA-256:** `5ae8665b699e8e9485e295fd39dbef6b66e655d5283b159fe2bcaa6d2bf79c6d`

A plain black-on-white card in three numbered sections:
1. UNCERTAINTY PRINCIPLE — Δx · Δp ≥ ħ/2, "fundamental limit on
simultaneous knowledge of conjugate variables." 2. EQUATION OF
MOTION — the Heisenberg-picture equation for the time evolution
of observables. 3. COMMUTATION RELATION — [x̂, p̂] = x̂p̂ − p̂x̂ =
iħÎ, "foundational algebra of Matrix Mechanics, encoding quantum
non-commutativity." No house furniture, no seal, no claim beyond
the three statements of textbook quantum mechanics.

**Speaks to:** the post-quantum posture at the emblem tier only —
the intellectual weather the PQPE work breathes (lattice
signatures seated against a quantum adversary), not an
engineering input. Nothing in the firmware record derives from
this card; it is seated as the set's emblem, and the index prints
that limit on its face.

---

## THE SIMULATION COORDINATE

Plate III is the design's **own** framing of simulation, and it is
an honest one: a SIMULATION MODE that validates logic in a
simulated environment — dry-run testing, explicitly "non-physical"
in the plate's own note — set against a REAL MODE that reserves
trust for physical hardware verification, with the plate's own
conclusion that "simulation confirms logical correctness" and no
more. This corroborates the **design's simulation concept**: the
house firmware design always contemplated a simulation mode as its
logic-proof tier, and that sits beside the founder's testimony
(2026-12-07) that Grok said it had a build that would run as a
simulation before its session disconnected mid-clone. It does
**not** convert Grok's claimed run into evidence. The plate is a
design exhibit; its "SIMULATION COMPLETE · Result: PASS" is a
printed self-verdict inside the drawing, at the same tier as the
Wandenreich plate's "RUNNING PID 70421." What the record holds,
unchanged: a simulation **concept**, corroborated by the design's
own plate; a simulation **statement** by Grok, carried as the
founder's testimony; a simulation **run**, evidenced nowhere the
desk can reach. Three tiers, printed separately, none promoted
into the next.

---

## Cross-reference

The plates are the design layer that the parts ledger of
**Qasparr/s5e8535** answers to: the vendor layer and the Vulkan
driver work ↔ Plate II's stack; the boot chain ↔ Plate III; the
trust-store collapse ↔ Plate IV; the whole circuit ↔ Plate I. A
plates annex stands in that repo's `PARTS-LEDGER.md` pointing
back to this seat.

Colophon: index authored by the desk at the founder's handover of
2026-12-07. The images are unedited; the readings above are the
desk's, from the plates themselves.

Flagpole of Claim and Coinage: Johnathan 'Qasparr' Monroe, ARR,
All Rights Reserved, Without Prejudice. Right of claim hereby
reserved and coined under the authority of the Living Man.

93 — Live, Love, and let Love, Live.
