from pathlib import Path
import csv
from statistics import mean

directory = Path(__file__).resolve().parent
lines = (directory / "Simulate.log").read_text().splitlines()
clock = int(next(line.split(",")[1] for line in lines if line.startswith("CLOCK,")))
assert clock == 1_000_000, f"Unexpected instruction clock: {clock}"
phases = [0x01, 0x03, 0x02, 0x06, 0x04, 0x0C, 0x08, 0x09]
phase_reads = []
display_reads = []
for line in lines:
    fields = line.split(",")
    if fields[0] in ("P", "D") and len(fields) == 3:
        time = int(fields[1]) * 1_000_000 // clock
        value = int(fields[2], 16)
        (phase_reads if fields[0] == "P" else display_reads).append((time, value))

expected_display = [0x6D06, 0x7106, 0x715B, 0x714F, 0x6D4F,
                    0x504F, 0x5006, 0x505B, 0x6D5B]
assert [code for _, code in display_reads] == expected_display, display_reads
assert not any(t < 69_000 for t, _ in phase_reads), "Short START pulse moved the motor."
assert phase_reads[-1][1] == 0 and 4_119_000 <= phase_reads[-1][0] <= 4_122_000
assert lines[-2] == "END,4350000,FF", "A winding was still energized at the end."

signs = []
hold_intervals = []
for (start, old), (end, new) in zip(phase_reads, phase_reads[1:]):
    if not (old and new):
        continue
    difference = (phases.index(new) - phases.index(old)) % len(phases)
    assert difference in (1, 7), f"Skipped phase at {end} us"
    sign = 1 if difference == 1 else -1
    if not signs or signs[-1] != sign:
        signs.append(sign)
        if sign == -1:
            hold_intervals.append(end - start)
assert signs == [1, -1], "Expected one direction reversal."
assert len(hold_intervals) == 1 and 99_000 <= hold_intervals[0] <= 104_000

windows = [
    ("F", 1, 5, 100_000, 244_000),
    ("F", 2, 15, 505_000, 695_000),
    ("F", 3, 30, 1_055_000, 1_195_000),
    ("r", 3, 30, 2_450_000, 2_695_000),
    ("r", 1, 5, 3_320_000, 3_615_000),
    ("r", 2, 15, 3_880_000, 4_095_000),
]
records = []
for direction, gear, target, low, high in windows:
    edges = [time for time, mask in phase_reads if mask == 1 and low <= time < high]
    periods = [second - first for first, second in zip(edges, edges[1:])]
    assert len(periods) >= 3, (direction, gear, periods)
    inferred_rpm = 60_000_000 * 8 / (4096 * mean(periods))
    error = (inferred_rpm / target - 1) * 100
    assert abs(error) <= 10, (direction, gear, inferred_rpm)
    records.append((direction, gear, target, len(periods), edges[0], edges[-1],
                    round(mean(periods), 2), round(inferred_rpm, 4), round(error, 4)))

with (directory / "Speed_results.csv").open("w", newline="") as handle:
    writer = csv.writer(handle)
    writer.writerow(("direction", "gear", "target_rpm", "complete_8_step_cycles",
                     "first_edge_us", "last_edge_us", "mean_8_step_period_us",
                     "inferred_rpm", "error_percent"))
    writer.writerows(records)
for row in records:
    print(f"{row[0]}{row[1]}: {row[7]:.4f} r/min ({row[8]:+.4f}%)")
print(f"Reversal bridge: {hold_intervals[0] / 1000:.2f} ms")
print("Debounce, 595 latch values, adjacent phases and stop priority: PASS")
