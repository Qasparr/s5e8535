# RUN SHEET — ENCLAVE ON-DEVICE DEMO (Termux, Galaxy A16)

The REAL lane's first rung: the house's own code running on your
phone's ARM64 silicon, in Termux user space. Four acts — the HVK
batteries, the HDEV batteries, the blooming onion blooming live,
and Cleopatra striking the face for the instant you run it.

SCOPE, printed on the demo's own face: user space only. No kernel
loading, no driver issuance, no flashing — by law, not by failure.
The Knox Vault stands.

## The road

The desk hands you **12 loose files** by muse.ai links. Open each
link in **Chrome Dev** and download; every file lands in your
**Downloads** folder, names unchanged:

`run-demo.sh` · `test_filter` · `test_core` · `test_touch` ·
`test_nfc` · `test_seats` · `blooming_onion_sim.py` ·
`root_corpus.py` · `bloom_loop.py` · `PLATES-INDEX.md` ·
`cleo-ephemeris.json` · `cleo_face.py`

(If a name arrives with ` (1)` on the end, a copy was already
there — delete the older one or rename the new one back before
Step 2.)

## Step 1 — Termux, once

Open Termux and paste:

```
pkg update -y && pkg install -y python
termux-setup-storage
```

Tap **Allow** when the storage permission asks. (Python is the
only install; the battery programs are statically linked and need
nothing.)

## Step 2 — assemble and run (one paste)

```
mkdir -p ~/enclave-demo/bin ~/enclave-demo/onion ~/enclave-demo/plates ~/enclave-demo/cleo
cd ~/storage/downloads
cp run-demo.sh ~/enclave-demo/
cp test_filter test_core test_touch test_nfc test_seats ~/enclave-demo/bin/
cp blooming_onion_sim.py root_corpus.py bloom_loop.py ~/enclave-demo/onion/
cp PLATES-INDEX.md ~/enclave-demo/plates/
cp cleo-ephemeris.json cleo_face.py ~/enclave-demo/cleo/
chmod +x ~/enclave-demo/run-demo.sh ~/enclave-demo/bin/*
~/enclave-demo/run-demo.sh
```

Nothing runs from Downloads — Android won't execute from shared
storage — so the paste moves everything into Termux's home first,
then runs it there.

## What success looks like, line by line

Act 1:
```
test_filter: 16 checks, 0 failures
test_core: 38 checks, 0 failures
```
(One honest line rides along: "DRM node: none answered" — the
phone has no DRM node for user space to meet; printed, not failed.)

Act 2:
```
hdev_touch: 21/21 checks passed
hdev_nfc: 11/11 checks passed
hdev seats: 50/50 checks passed
```

Act 3: three bloom cycles print their seatings and metrics,
climbing to `"pass_rate_pct": 100.0`, and close with:
```
root unchanged: True
```
The desk runs this act in seconds; the phone may take a minute.
Let it finish — the lattice is large and the root is strict.

Act 4: the face for the instant you run it — Sol, Luna and Venus
in their signs, then the count line in the dress, e.g.:
```
dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
```
(your date will name its own Moon, Day, dies and Anno).

The close:
```
DEMO COMPLETE — all four acts passed on this device.
SCOPE: USER-SPACE DEMO — contracts proven on real silicon;
kernel loading not attempted, by law not by failure.
```

## If a line parts

- **Permission denied** on a program → the `chmod` line didn't
  run, or the file was copied after it. Re-run the `chmod` line.
- **python3 not found** → Step 1's install didn't finish; the
  demo script will stop and print the install line itself.
- **A file missing in Downloads** → re-open its link in Chrome
  Dev; the script names nothing it cannot see, and a missing
  copy shows as a plain `cp` error naming the file.

93 — Live, Love, and let Love, Live.
