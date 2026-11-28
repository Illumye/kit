#!/usr/bin/env python3
"""
Reads the JSON report WP writes with -wp-report-json and fails unless every
goal in it was proved. WP exits 0 whatever it managed, so without this a goal
that timed out would pass for a proof. An empty report fails as well: proving
nothing is not a pass.

    python3 tests/proof/check.py report.json
"""

import json
import sys


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print("usage: check.py report.json", file=sys.stderr)
        return 2

    with open(argv[1], encoding="utf-8") as f:
        goals = json.load(f)

    # A goal without the field counts as open: a change in WP's format must
    # not turn into a silent pass.
    failed = [g for g in goals if g.get("passed") is not True]
    for g in failed:
        print(f"{g['file']}:{g['line']}: {g['function']}: {g['goal']} ({g['verdict']})")

    print(f"proof: {len(goals) - len(failed)} / {len(goals)} goals proved")
    return 1 if failed or not goals else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
