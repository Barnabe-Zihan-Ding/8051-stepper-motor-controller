"""Recompute the signed speeds from paired Proteus readouts."""
import csv
import math
from pathlib import Path


def main():
    directory = Path(__file__).resolve().parent / "Proteus"
    with (directory / "Proteus_Shaft_RPM.csv").open(encoding="utf-8-sig", newline="") as handle:
        records = list(csv.DictReader(handle))
    targets = {"F1": 5, "F2": 15, "F3": 30, "r1": -5, "r2": -15, "r3": -30, "S2": 0}
    assert sorted(row["state"] for row in records) == sorted(targets), "Unexpected state coverage"
    for row in records:
        state = row["state"]
        target = targets[state]
        assert float(row["target_rpm"]) == target, state
        elapsed = float(row["end_time_s"]) - float(row["start_time_s"])
        assert elapsed > 0, state
        delta = (float(row["end_angle_deg"]) - float(row["start_angle_deg"]) + 180) % 360 - 180
        assert math.isclose(delta, float(row["unwrapped_delta_deg"]), abs_tol=0.0005), state
        rpm = delta / (6 * elapsed)
        assert math.isclose(rpm, float(row["shaft_rpm"]), abs_tol=0.00051), state
        error = abs((rpm - target) / target) * 100 if target else 0
        assert math.isclose(error, float(row["absolute_error_percent"]), abs_tol=0.00051), state
        assert (error <= 10 if target else delta == 0), state
        for field in ("start_screenshot", "end_screenshot"):
            with (directory / row[field]).open("rb") as capture:
                assert capture.read(8) == b"\x89PNG\r\n\x1a\n", row[field]
        print(f"{state}: {rpm:+.3f} rpm over {elapsed:.6f} s")
    print("All six moving states and the stopped shaft passed.")


if __name__ == "__main__":
    main()
