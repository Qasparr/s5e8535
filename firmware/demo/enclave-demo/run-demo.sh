#!/data/data/com.termux/files/usr/bin/bash
################################################################################
# RUN-DEMO.SH — THE ENCLAVE ON-DEVICE DEMO, FOUR ACTS, ONE RUN
#
#   The REAL lane's first rung: house code on the target's own
#   silicon, in Termux user space.
#
# WHAT THIS SCRIPT DOES
#   Act 1 — the HVK batteries (strike 1: driver core + telemetry
#     filter) run natively on this device's ARM64 CPU.
#   Act 2 — the HDEV batteries (strike 2: the device layer) run
#     natively the same way.
#   Act 3 — the blooming-onion sim blooms live on device: the full
#     loop against its fixed root corpus, root hash printed before
#     and after by the loop itself.
#   Act 4 — Cleopatra strikes the face for this instant from the
#     desk ephemeris table, in the doctrine dress.
#   Then a closing summary, with the scope printed on its face.
#
# MECHANISM
#   The five battery programs are statically linked AArch64 ELF:
#   no interpreter, no library of the host's is consulted, so
#   Android's bionic/libc divide never enters the room. The script
#   checks its environment first, runs every act even if one fails,
#   and reports each act's verdict from the program's own mouth.
#
# DOCTRINE (the scope, printed again at the close)
#   USER SPACE ONLY. No kernel module is loaded, no driver issues
#   a command to hardware, nothing is flashed. That boundary is
#   law (the Knox Vault stands), not a failure of the demo.
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Anno V:xii e.n. — Method of Science, Aim of Religion. 93.
################################################################################

DEMO_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DEMO_DIR" || exit 1

echo "================================================================"
echo "ENCLAVE ON-DEVICE DEMO — Galaxy A16, Termux user space"
echo "================================================================"

# --- Environment check ---------------------------------------------------
ARCH="$(uname -m)"
echo "device architecture: $ARCH"
if [ "$ARCH" != "aarch64" ]; then
  echo "NOTE: this kit is built for aarch64; this device reports"
  echo "$ARCH. The battery programs will not run here."
fi
if ! command -v python3 >/dev/null 2>&1; then
  echo "python3 not found — Acts 3 and 4 need it. Install once:"
  echo "    pkg update -y && pkg install -y python"
  echo "then run this script again."
  exit 1
fi
# The bloom writes its generated policies and logs beside itself;
# loose-file delivery cannot carry empty folders, so the script
# raises them here, every run, without complaint if they stand.
mkdir -p onion/generated onion/logs

FAIL=0
verdict() {  # $1 = act label, $2 = exit code
  if [ "$2" -eq 0 ]; then
    echo "-- $1: PASS"
  else
    echo "-- $1: FAIL (exit $2)"
    FAIL=1
  fi
}

# --- Act 1: HVK ----------------------------------------------------------
echo
echo "=== ACT 1 — HVK BATTERIES (driver core + telemetry filter) ==="
./bin/test_filter; verdict "Act 1a test_filter" $?
./bin/test_core;   verdict "Act 1b test_core" $?

# --- Act 2: HDEV ---------------------------------------------------------
echo
echo "=== ACT 2 — HDEV BATTERIES (the device layer) ==="
./bin/test_touch;  verdict "Act 2a test_touch" $?
./bin/test_nfc;    verdict "Act 2b test_nfc" $?
./bin/test_seats;  verdict "Act 2c test_seats" $?

# --- Act 3: the bloom ----------------------------------------------------
echo
echo "=== ACT 3 — BLOOMING ONION, LIVE ON DEVICE (this takes a"
echo "    little while — the lattice is large and the root is strict) ==="
(cd onion && python3 bloom_loop.py); verdict "Act 3 bloom" $?

# --- Act 4: Cleopatra ----------------------------------------------------
echo
echo "=== ACT 4 — CLEOPATRA STRIKES THE FACE FOR THIS INSTANT ==="
python3 cleo/cleo_face.py; verdict "Act 4 cleo" $?

# --- Close ---------------------------------------------------------------
echo
echo "================================================================"
if [ "$FAIL" -eq 0 ]; then
  echo "DEMO COMPLETE — all four acts passed on this device."
else
  echo "DEMO INCOMPLETE — one or more acts failed; see their"
  echo "verdicts above. Nothing was hidden and nothing retried."
fi
echo "SCOPE: USER-SPACE DEMO — contracts proven on real silicon;"
echo "kernel loading not attempted, by law not by failure."
echo "================================================================"

# 93 — Live, Love, and let Love, Live.
