#!/usr/bin/env python3
"""Preview a goalkeeper training session without the machine.

Mirrors the random-shot ranges in the Arduino firmware so a coach can
see the kind of sequence the machine will produce.

Examples:
    python3 tools/simulate_shots.py --shots 20
    python3 tools/simulate_shots.py --shots 20 --seed 7 --fixed
    python3 tools/simulate_shots.py --self-test
"""

import argparse
import random
import sys

PAN_MIN, PAN_MAX = 60, 120
TILT_MIN, TILT_MAX = 70, 110
MAX_CURVE_OFFSET = 15


def plan_shots(count, seed=None, fixed=False):
    rng = random.Random(seed)
    shots = []
    for number in range(1, count + 1):
        if fixed:
            pan, tilt, curve = 90, 90, 0
        else:
            pan = rng.randint(PAN_MIN, PAN_MAX)
            tilt = rng.randint(TILT_MIN, TILT_MAX)
            curve = rng.randint(-MAX_CURVE_OFFSET, MAX_CURVE_OFFSET)
        side = "centre" if pan == 90 else ("left" if pan < 90 else "right")
        height = "mid" if tilt == 90 else ("low" if tilt < 90 else "high")
        shots.append(
            {"number": number, "pan": pan, "tilt": tilt, "curve": curve,
             "side": side, "height": height}
        )
    return shots


def self_test():
    shots = plan_shots(500, seed=42)
    assert all(PAN_MIN <= s["pan"] <= PAN_MAX for s in shots)
    assert all(TILT_MIN <= s["tilt"] <= TILT_MAX for s in shots)
    assert all(abs(s["curve"]) <= MAX_CURVE_OFFSET for s in shots)
    fixed = plan_shots(5, fixed=True)
    assert all(s["pan"] == 90 and s["tilt"] == 90 for s in fixed)
    print("self-test passed: 500 random shots inside safe limits")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--shots", type=int, default=20)
    parser.add_argument("--seed", type=int, default=None)
    parser.add_argument("--fixed", action="store_true",
                        help="centre shots only, like fixed mode")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()

    if args.self_test:
        self_test()
        return 0
    if args.shots < 1:
        parser.error("--shots must be at least 1")

    print(f"{'#':>3}  {'side':<7} {'height':<7} {'pan':>4} {'tilt':>5} {'curve':>6}")
    for shot in plan_shots(args.shots, seed=args.seed, fixed=args.fixed):
        print(f"{shot['number']:>3}  {shot['side']:<7} {shot['height']:<7} "
              f"{shot['pan']:>4} {shot['tilt']:>5} {shot['curve']:>+6}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
