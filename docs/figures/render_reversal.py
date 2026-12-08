"""Render the README animation from the bundled traces (Pillow and matplotlib)."""
import csv
import math
from bisect import bisect_right
from functools import lru_cache
from pathlib import Path

import matplotlib
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
FONTS = Path(matplotlib.get_data_path()) / "fonts" / "ttf"
OUT = ROOT / "docs/images/gear-three-reversal.gif"
W, H = 1100, 568
WHITE, INK, GRAY = "#ffffff", "#192a35", "#4b5c65"
BLUE, CORAL, GOLD = "#216b99", "#be5144", "#8a652c"
GRID, LIGHT = "#dfe6e8", "#f2f5f5"
ORDER = [1, 3, 2, 6, 4, 12, 8, 9]
DIR = 1.200  # PORT3=0xFB in the debugger input schedule.
BEGIN, END = 1.020, 2.480

@lru_cache(maxsize=None)
def font(size, face):
    name = {"regular": "DejaVuSans", "bold": "DejaVuSans-Bold",
            "serif": "DejaVuSerif", "mono": "DejaVuSansMono"}[face]
    return ImageFont.truetype(str(FONTS / (name + ".ttf")), size)

def lettering(draw, x, y, value, size, face="regular", color=INK, anchor="la"):
    draw.text((x, y), value, font=font(size, face), fill=color, anchor=anchor)

def signals():
    times, counts, speeds = [], [], []
    count = 0
    prev = None
    hold = None
    sign_history = []
    lines = (ROOT / "Verification/Simulate.log").read_text().splitlines()
    clock = int(next(line.split(",")[1] for line in lines if line.startswith("CLOCK,")))
    for line in lines:
        if not line.startswith("P,"):
            continue
        _, tick, mask = line.split(",")
        t, value = int(tick) / clock, int(mask, 16)
        if t > END + 0.04 or not value:
            break
        idx = ORDER.index(value)
        if prev is not None:
            step = (idx - prev) % 8
            assert step in (1, 7)
            sign = 1 if step == 1 else -1
            if sign == -1 and hold is None:
                hold = times[-1], t
            sign_history.append(sign)
            count += sign
            # Exclude windows spanning the hold or a change of direction.
            if len(sign_history) >= 8 and len(set(sign_history[-8:])) == 1:
                if hold is None or t < hold[0] or times[-8] >= hold[1]:
                    rpm = sign * 8 * 60 / (4096 * (t - times[-8]))
                    speeds.append((t, rpm))
        times.append(t)
        counts.append(count)
        prev = idx
    assert hold and abs(hold[1] - hold[0] - 0.1022) < 1e-6
    return times, counts, speeds, hold

def xy(t, rpm):
    return round(450 + (t - BEGIN) / (END - BEGIN) * 594), round(309 - rpm * 2.63)

def dial_point(angle, radius):
    angle = math.radians(angle - 90)
    return 222 + radius * math.cos(angle), 302 + radius * math.sin(angle)

def path_segments(speeds, hold):
    segments = [[], []]
    for t, rpm in speeds:
        if BEGIN <= t <= END:
            segments[int(t > hold[1])].append((t, xy(t, rpm)))
    return segments

def still(hold, segments):
    im = Image.new("RGB", (W, H), WHITE)
    d = ImageDraw.Draw(im)
    lettering(d, 40, 22, "Reversing a stepper motor", 43, "serif")
    lettering(d, 42, 85, "Gear 3   /   30 rpm forward to 30 rpm reverse", 21, color=GRAY)
    d.line((42, 126, 1058, 126), fill=INK, width=2)
    lettering(d, 44, 148, "Commanded shaft angle", 23, "bold")
    lettering(d, 425, 148, "Phase-derived speed", 23, "bold")
    d.line((389, 148, 389, 456), fill=GRID, width=1)
    # Shaft-angle scale; positive angles advance clockwise in this diagram.
    for angle in range(0, 360, 5):
        d.line((dial_point(angle, 81 if angle % 30 == 0 else 86), dial_point(angle, 92)),
               fill=GRAY if angle % 30 == 0 else GRID, width=2)
    d.ellipse((151, 231, 293, 373), fill=LIGHT, outline=GRID, width=2)
    d.line((dial_point(0, 68), dial_point(0, 13)), fill=GRID, width=2)
    for ang, value in [(0, "0°"), (90, "+90°"), (-90, "−90°")]:
        x, y = dial_point(ang, 113 if ang else 109)
        lettering(d, x, y, value, 15, anchor="mm", color=GRAY)
    # Shade the measured edge-to-edge hold, and leave the speed trace open there.
    x1, x2 = xy(hold[0], 0)[0], xy(hold[1], 0)[0]
    d.rectangle((x1, 211, x2, 404), fill="#faf0db")
    lettering(d, (x1+x2)/2, 191, "102.2 ms hold", 16, color=GOLD, anchor="mm")
    for val in [-30, -15, 0, 15, 30]:
        y = xy(DIR, val)[1]
        d.line((450, y, 1044, y), fill=GRID, width=2 if val == 0 else 1)
        lettering(d, 440, y, str(val), 15, color=GRAY, anchor="rm")
    lettering(d, 425, 199, "rpm", 14, color=GRAY)
    xdir = xy(DIR, 0)[0]
    for y in range(214, 404, 8):
        d.line((xdir, y, xdir, y+4), fill=GRAY)
    lettering(d, xdir, 191, "DIR ↓", 16, "bold", anchor="mm")
    for dt in [0, .3, .6, .9, 1.2]:
        x = xy(DIR + dt, 0)[0]
        d.line((x, 405, x, 410), fill=GRAY)
        lettering(d, x, 417, f"{dt:.1f}", 15, color=GRAY, anchor="ma")
    lettering(d, 746, 452, "Time from DIR input (s)", 17, color=GRAY, anchor="mm")
    for segment in segments:
        d.line([p for _, p in segment], fill="#b9c9cf", width=3)
    with (ROOT / "Verification/Proteus/Proteus_Shaft_RPM.csv").open(encoding="utf-8-sig") as f:
        shaft = {r["state"]: float(r["shaft_rpm"]) for r in csv.DictReader(f)}
    d.line((42, 479, 1058, 479), fill=GRID, width=2)
    lettering(d, 44, 499, "Proteus shaft readings", 21, "bold")
    lettering(d, 44, 529, "Independent steady-state measurements", 16, color=GRAY)
    lettering(d, 484, 503, f"Forward  {shaft['F3']:+.3f} rpm", 22, color=BLUE)
    lettering(d, 800, 503, f"Reverse  {shaft['r3']:+.3f} rpm", 22, color=CORAL)
    return im

def render():
    times, counts, speeds, hold = signals()
    segments = path_segments(speeds, hold)
    base = still(hold, segments)
    origin = counts[bisect_right(times, DIR) - 1]
    frames, durations = [], []
    for i in range(121):
        t = BEGIN + (END - BEGIN) * i / 120
        count = counts[bisect_right(times, t) - 1]
        angle = (count - origin) * 360 / 4096
        if t < DIR:
            state, color = "Forward", BLUE
        elif t < DIR + 0.020:
            state, color = "DIR requested", BLUE
        elif t < hold[0]:
            state, color = "Decelerating", BLUE
        elif t < hold[1]:
            state, color = "Holding CD", GOLD
        else:
            state, color = "Reverse", CORAL
        frame = base.copy()
        d = ImageDraw.Draw(frame)
        lettering(d, 1057, 86, state, 23, "bold", color=color, anchor="ra")
        if abs(angle) >= 1:
            start, end = sorted((-90, angle - 90))
            d.arc((147, 227, 297, 377), start, end, fill=color, width=3)
        d.line((dial_point(angle, -11), dial_point(angle, 69)), fill=color, width=6)
        tip = dial_point(angle, 69)
        d.ellipse((tip[0]-5, tip[1]-5, tip[0]+5, tip[1]+5), fill=color)
        d.ellipse((213,293,231,311), fill=INK)
        d.ellipse((219,299,225,305), fill=WHITE)
        lettering(d, 222, 429, f"{angle:+.1f}°", 32, "mono", color=color, anchor="mm")
        for segment, curve_color in zip(segments, (BLUE, CORAL)):
            past = [p for sec,p in segment if sec <= t]
            if len(past) > 1:
                d.line(past, fill=curve_color, width=4)
        x = xy(t, 0)[0]
        d.line((x, 213, x, 405), fill=color, width=2)
        d.polygon([(x-5,207),(x+5,207),(x,214)], fill=color)
        frames.append(frame.convert("P", palette=Image.Palette.ADAPTIVE, colors=96))
        durations.append(70)
    durations[0], durations[-1] = 900, 1200
    frames[0].save(OUT, save_all=True, append_images=frames[1:],
                   duration=durations, loop=0, optimize=True, disposal=1)

if __name__ == "__main__":
    render()
