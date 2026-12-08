#!/usr/bin/env python3
################################################################################
# CLEO_FACE.PY — THE ON-DEVICE CONSUMER OF THE CLEO DESK EPHEMERIS
#
#   Cleopatra is the system clock; this is her smallest reader.
#
# WHAT THIS PROGRAM DOES
#   Reads the desk ephemeris table (cleo-ephemeris.json, format
#   cleo-desk-ephemeris/1) and strikes the CLEO face for the current
#   instant: the apparent longitudes of Sol, Luna and Venus by the
#   mechanism's own recipe, and the count (Moon / Day, dies, Anno)
#   from the table's daily row for the America/Detroit civil date —
#   the same face the desk strikes, printed in the doctrine dress.
#
# MECHANISM (MECHANISM-DESIGN.md §III, followed exactly)
#   Longitude at an instant: the grids are uniform, so one index
#   computation and one linear interpolation per body from the
#   stored unwrapped integers of 1e-4 degree, taken mod 360 at
#   render. No search, no astronomy library, no network.
#   The count at a date: the daily row is read directly; its fields
#   are the doctrine mechanism's own output, never re-derived here.
#   Rendering: nearest minute, half up — the one convention,
#   everywhere. A Day Out of Time (dot 1, or Second, dot 2) prints
#   in place of the Moon/Day count.
#
# DOCTRINE
#   Past the table's edge the mechanism is silent by design: this
#   consumer prints that the instant is beyond the table and does
#   not extrapolate, stretch the last interval, or wrap the table.
#   Timekeeping is the device's office: the consumer takes the
#   instant it is handed (the device clock) and the Detroit civil
#   date from the device's zone data when present, falling back to
#   the device's local date with the fallback printed on the face.
#
# USAGE:  python3 cleo_face.py [TABLE.json] [INSTANT]
#   INSTANT, when given, is UTC in the form 2026-12-07T18:03:00Z
#   (a desk-side test gear; on device it is omitted and the face is
#   struck for now).
#
# TIER: REAL silicon, USER SPACE. This reader runs on the device
#   itself; it proves the mechanism's dress on the target hardware.
#   It touches no driver, no kernel, nothing outside its own files.
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Anno V:xii e.n. — Method of Science, Aim of Religion. 93.
################################################################################

import json
import math
import os
import sys
from datetime import date, datetime, timezone

SIGNS = ["Aries", "Taurus", "Gemini", "Cancer", "Leo", "Virgo",
         "Libra", "Scorpio", "Sagittarius", "Capricorn", "Aquarius",
         "Pisces"]
DIES = ["Lunae", "Martis", "Mercurii", "Jovis", "Veneris",
        "Saturnii", "Solis"]            # row index: Mon 0 .. Sun 6
PHASES = ["New Moon", "Waxing Crescent", "First Quarter",
          "Waxing Gibbous", "Full Moon", "Waning Gibbous",
          "Last Quarter", "Waning Crescent"]


def parse_utc(s):
    return datetime.strptime(s, "%Y-%m-%dT%H:%M:%SZ").replace(
        tzinfo=timezone.utc)


def lon_at(body, t, epoch):
    # MECHANISM: x is the instant in grid steps; i = floor(x),
    # f = x - i; longitude = (L[i] + f*(L[i+1]-L[i])) / 10000,
    # mod 360 at render. i is clamped to the last full interval —
    # the clamp serves only the domain's final instant; the domain
    # check in main() refuses anything past the edge before this.
    x = (t - epoch).total_seconds() / body["step_s"]
    i = int(math.floor(x))
    i = max(0, min(i, body["n"] - 2))
    f = x - i
    L = body["lon_e4"]
    return (L[i] + f * (L[i + 1] - L[i])) / 10000.0 % 360.0


def render_body(name, lon):
    # MECHANISM: round the longitude to the nearest minute, half
    # up (floor of minutes + 0.5), then split into sign, degrees
    # in sign, minutes — and the whole ecliptic degree beside it,
    # in the canonical dress of MECHANISM-DESIGN §III.3.
    total_min = int(math.floor(lon * 60.0 + 0.5)) % (360 * 60)
    deg_total, minute = divmod(total_min, 60)
    sign = SIGNS[deg_total // 30]
    return (f"{name} in {deg_total % 30}° {minute:02d}' {sign} "
            f"({deg_total}° {minute:02d}' ecliptical)")


def roman(n):
    # MECHANISM: standard subtractive Roman numerals; 0 renders
    # "0" — the design's own rule for a zero docosade or remainder.
    if n == 0:
        return "0"
    out = []
    for value, glyph in ((1000, "M"), (900, "CM"), (500, "D"),
                         (400, "CD"), (100, "C"), (90, "XC"),
                         (50, "L"), (40, "XL"), (10, "X"), (9, "IX"),
                         (5, "V"), (4, "IV"), (1, "I")):
        while n >= value:
            out.append(glyph)
            n -= value
    return "".join(out)


def detroit_date(t_utc):
    # MECHANISM: the count is struck by America/Detroit civil
    # dates. The device's zone data answers when present; when it
    # is not, the device's own local date is used and the face
    # prints the fallback — a consumer never silently substitutes
    # one anchor for another.
    try:
        from zoneinfo import ZoneInfo
        return t_utc.astimezone(ZoneInfo("America/Detroit")).date(), \
            "America/Detroit (zone data)"
    except Exception:
        return t_utc.astimezone().date(), \
            "device local date (Detroit zone data not found)"


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    table_path = (sys.argv[1] if len(sys.argv) > 1
                  else os.path.join(here, "cleo-ephemeris.json"))
    with open(table_path) as f:
        tab = json.load(f)

    epoch = parse_utc(tab["epoch_utc"])
    end = parse_utc(tab["end_utc"])
    if len(sys.argv) > 2:
        t = parse_utc(sys.argv[2])
    else:
        t = datetime.now(timezone.utc)

    print("CLEO — Celestial Lunisolar Ecliptical Oscillations")
    print(f"  instant: {t.strftime('%Y-%m-%dT%H:%M:%SZ')} (UTC)")

    # The domain check comes first: past the edge, silence.
    if t < epoch or t > end:
        print("  This instant is BEYOND THE TABLE "
              f"({tab['epoch_utc']} .. {tab['end_utc']}).")
        print("  The mechanism is silent by design: no "
              "extrapolation, no wrapped table.")
        return 0

    sol = lon_at(tab["bodies"]["sun"], t, epoch)
    luna = lon_at(tab["bodies"]["moon"], t, epoch)
    venus = lon_at(tab["bodies"]["venus"], t, epoch)
    sol_line = render_body("Sol", sol)
    luna_line = render_body("Luna", luna)
    print(f"  {sol_line}")
    print(f"  {luna_line}")
    print(f"  {render_body('Venus', venus)}")

    # The count: the daily row for the Detroit civil date, read
    # directly — row index is the date's offset from first_date.
    ddate, anchor = detroit_date(t)
    first = date.fromisoformat(tab["daily"]["first_date"])
    idx = (ddate - first).days
    rows = tab["daily"]["rows"]
    if idx < 0 or idx >= len(rows):
        print(f"  Detroit civil date {ddate} has no row in the "
              "table. The count is silent by design.")
        return 0
    moon, day, dot, ty, dies, elong_e2, illum_e3 = rows[idx]

    anno = (f"Anno {roman(ty // 22)}:{roman(ty % 22).lower()} e.n.")
    if dot == 1:
        count = "Day Out of Time"
    elif dot == 2:
        count = "Second Day Out of Time"
    else:
        count = f"Moon {moon} / Day {day} of 28"
    print(f"  {sol_line}, {luna_line}, dies {DIES[dies]}, "
          f"{count}, {anno}")
    print(f"  count anchor: {anchor}; date {ddate}")

    # Phase is the bodies' own testimony (elongation/illumination
    # at the row's noon), never a claim of the counted Moon.
    elong = elong_e2 / 100.0
    station = int(elong / 45.0 + 0.5) % 8
    print(f"  Luna's elongation {elong:.2f}° — {PHASES[station]}, "
          f"illuminated {illum_e3 / 10.0:.1f}%")
    print("  Sky: DE421 desk ephemeris, apparent/of-date, "
          "desk-computed (span "
          f"{tab['epoch_utc']} .. {tab['end_utc']})")
    return 0


if __name__ == "__main__":
    sys.exit(main())

# 93 — Live, Love, and let Love, Live.
