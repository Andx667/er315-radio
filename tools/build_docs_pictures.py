"""Draw the labelled radio window pictures for the docs (docs/images/<radio>_controls.png).

Run from the repository root after the gui step of build_models.py:

    python tools/build_docs_pictures.py [radio ...]

Each picture is the radio's window as the game shows it: the window picture, its knob pictures
and the LCD's home screen in Arma's LCD14 font, with labels: a blue heading and a short text at
the side, and a thin line from there to the control (straight, or with one turn). Positions come
from the generated gui_layout.hpp, so the lines follow the build. Each picture is written twice
on a transparent background, in the colours of the docs' light and dark theme
(<radio>_controls.png, <radio>_controls_dark.png). Copied from M3TR Radio Suite. Needs Pillow,
Arma 3 Tools (ImageToPAA, BankRev, see build_models.py), the game (ARMA3, for the font) and
Windows' Arial.
"""

import argparse
import os
import re
import struct
import subprocess
import tempfile

import numpy as np
from PIL import Image, ImageDraw, ImageFont

import build_models as bm

ARMA3 = os.environ.get("ARMA3", r"E:\SteamLibrary\steamapps\common\Arma 3")
BANKREV = os.path.join(bm.A3_TOOLS, "BankRev", "BankRev.exe")
OUT = os.path.join(bm.ROOT, "docs", "images")
FONT, FONT_BOLD = r"C:\Windows\Fonts\arial.ttf", r"C:\Windows\Fonts\arialbd.ttf"
LCD = (48, 51, 92)
# File suffix -> heading (and line) and text colour: the docs theme's link blues (docs/stylesheets/extra.css)
# with black, and for the dark theme (shown with #only-dark) its lighter blue with light grey
VARIANTS = {"": ((26, 117, 168), (20, 20, 20)), "_dark": ((88, 182, 228), (215, 218, 205))}
# Window picture scale, label column width, line width
SCALE, COLUMN, LINE = 0.6, 330, 2
# Knobs at their default position (channel 0, volume 0.8, PWR, squelch 0)
KNOBS = {"channel": "channel_0", "volume": "volume_4", "power": "power_2", "squelch": "squelch_0"}

# Labels: side ("left"/"right"), the y of its line (fraction of the window picture; outside the
# radio for a label above or below it), heading, text, and what the line points at: a region
# of gui_layout.hpp, "key:<name>" or [x, y] (fractions of the window picture), optionally with an
# offset [dx, dy] in fractions. The line runs from the label to the target's x, then straight to
# it; give labels on one side x turns that don't cross.
# Optional: "scale" instead of SCALE, "knobs" instead of KNOBS, and for a window of several pictures
# "size", the window in pixels, and "pictures": picture name, layout file, macro prefix and where it
# lies in the window (x, y, width, height).
RADIOS = {
    "radio": {
        "addon": "radio",
        "out": "er315",
        "dialog": "RscRadioDialog.hpp",
        "values": {"channel": "0", "rxtx": "", "frequency": "40.000"},
        "labels": [
            # One line of text each: the window is wide and low, so the labels sit close together.
            # The keypad's bottom row and the mode switch are labelled below the radio.
            ["right", 0.215, "Display", "Channel, R / T, frequency", "display"],
            ["right", 0.33, "G: Channel", "Channel 0-6", "channel"],
            ["right", "squelch", "D: Squelch", "0, SQ, 150Hz (tone)", "squelch"],
            ["right", "volume", "E: Volume", "Left click up, right click down", "volume"],
            ["right", "battery", "K: 24 V socket", "Puts in your fullest spare battery", "battery"],
            ["left", "key:5", "Keypad", "Digits on CH and F", "key:5"],
            ["left", "key:menu", "MENU", "Delete digit, back to home", "key:menu"],
            ["left", 1.06, "▲", "Next channel; previous page", "key:up"],
            ["left", 1.15, "→", "Next menu page", "key:next"],
            ["left", 1.24, "ENTR", "Confirm input", "key:entr"],
            ["left", 1.33, "F: Mode switch", "0 (off), RX (receive only), PWR", "power"],
        ],
    },
    "trc532": {
        "addon": "trc532",
        "out": "trc532",
        "scale": 0.4,
        # Like RscRadioDialog.hpp places them
        "size": (3072, 2048),
        "pictures": [("trc532", "gui_layout.hpp", "GUI", (0, 0, 1024, 2048)),
                     ("trc532_top", "gui_layout_top.hpp", "GUI_TOP", (1024, 0, 2048, 1024))],
        # 44.300 MHz
        "knobs": {"antenna_overlay": "antenna_overlay_0", "battery": "battery_0", "volume": "volume_4", "power": "power_2",
                  "khz": "khz_0", "khz100": "khz100_3", "mhz": "mhz_3"},
        "labels": [
            ["left", 0.645, "Volume", "Left click up, right click down", "volume"],
            ["left", 0.8, "Power switch", "Off, low power, high power", "power"],
            ["left", "battery", "Battery", "Click: take out, or put in\nyour fullest spare", "battery"],
            ["right", "audio", "Audio socket", "Click: headset or loudspeaker", "audio"],
            ["right", 0.56, "Right knob", "41 to 50 MHz", "mhz"],
            ["right", 0.66, "Middle knob", "100 kHz steps, 0 to 9", "khz100"],
            ["right", 0.76, "Left knob", "00, 25, 50, 75 kHz", "khz"],
        ],
    },
}


def macros(path):
    text = open(path, encoding="utf-8").read()
    values = {name: float(value) for name, value in re.findall(r"#define (\w+) (-?[\d.]+)\n", text)}
    keys = re.search(r"#define \w*KEYS (\{.*\})", text)
    parsed = {}
    if keys:
        for name, *box in re.findall(r'\{"(\w+)", ([\d.]+), ([\d.]+), ([\d.]+), ([\d.]+)\}', keys.group(1)):
            parsed[name] = [float(v) for v in box]
    return values, parsed


def to_png(paa, png):
    subprocess.run([bm.IMAGE_TO_PAA, paa, png], check=True, capture_output=True)
    return Image.open(png).convert("RGBA")


class Lcd14:
    # Arma's LCD14 font (lcd46: the largest size), from the game's uifonts_f_data.pbo. The glyph
    # table holds per glyph: index (character - 32), sheet, x, y, width, height, advance.
    CELL, INK_TOP = 71, 21

    def __init__(self, tmp):
        subprocess.run([BANKREV, "-f", tmp, os.path.join(ARMA3, "Addons", "uifonts_f_data.pbo")], check=True, capture_output=True)
        folder = os.path.join(tmp, "uifonts_f_data", "fonts", "lcd14")
        raw = open(os.path.join(folder, "lcd46.fxy"), "rb").read()
        records = (struct.unpack_from("<7H", raw, 8 + 14 * i) for i in range((len(raw) - 8) // 14))
        self.glyphs = {r[0] + 32: r[1:] for r in records}
        self.sheets = {}
        self.folder, self.tmp = folder, tmp

    def glyph(self, c):
        if c == " ":
            # No advance in the table; the game leaves a gap about a character wide
            return None, self.glyphs[ord("0")][5]
        sheet, x, y, w, h, advance = self.glyphs[ord(c)]
        if sheet not in self.sheets:
            name = f"lcd46-{sheet:02d}"
            self.sheets[sheet] = to_png(os.path.join(self.folder, name + ".paa"), os.path.join(self.tmp, name + ".png"))
        return self.sheets[sheet].crop((x, y, x + w, y + h)), advance

    def width(self, text, size):
        return sum(self.glyph(c)[1] for c in text) * size / self.CELL

    def draw(self, canvas, text, x, top, size):
        # size: the font size (sizeEx) in px, which the game maps to the glyph cell's height
        k = size / self.CELL
        for c in text:
            glyph, advance = self.glyph(c)
            if glyph is not None:
                glyph = glyph.resize((max(1, round(glyph.width * k)), max(1, round(glyph.height * k))), Image.LANCZOS)
                ink = Image.new("RGBA", glyph.size, LCD + (0,))
                ink.putalpha(glyph.getchannel("A"))
                canvas.alpha_composite(ink, (round(x), round(top)))
            x += advance * k


def draw_lcd(canvas, font, dialog, display, values):
    # Home screen controls of the dialog: class X: Base {LCD_POS(x, y, w, h); key = value; ...};
    dx, dy, dw, dh = display
    width, height = canvas.size
    classes = {}
    for name, base, body in re.findall(r"class (\w+): ([\w(),]+) \{(LCD_POS\([^}]*)\};", open(dialog, encoding="utf-8").read()):
        props = dict(classes.get(base, {}))
        props["kind"] = props.get("kind") or {"EGVAR(common,LcdText)": "text", "EGVAR(common,LcdSegment)": "segment",
                                              "EGVAR(common,LcdBar)": "bar"}.get(base)
        props["pos"] = [float(v) for v in re.search(r"LCD_POS\(([^)]*)\)", body).group(1).split(",")]
        props.update({k: v.strip().strip('"') for k, v in re.findall(r"(\w+) = ([^;]+);", body)})
        classes[name] = props
    draw = ImageDraw.Draw(canvas)
    for props in classes.values():
        if props.get("er315_page", "home") != "home":
            continue
        fx, fy, fw, fh = props["pos"]
        left, top = (dx + fx * dw) * width, (dy + fy * dh) * height
        w, h = fw * dw * width, fh * dh * height
        field = props.get("er315_field", "")
        value = values.get(field)
        if props["kind"] == "segment":
            if field == "" or value >= int(props.get("er315_segment", 0)):
                draw.rectangle([left, top, left + w, top + h], fill=LCD)
        elif props["kind"] == "bar":
            draw.rectangle([left, top, left + w, top + h], outline=LCD, width=2)
            draw.rectangle([left, top, left + w * value, top + h], fill=LCD)
        else:
            # Like renderGui: an empty field shows the control's own text
            text = props.get("text", "") if value is None else props.get("er315_format", "%1").replace("%1", str(value))
            x = {0: left, 1: left + w - font.width(text, h), 2: left + (w - font.width(text, h)) / 2}[int(props.get("style", 0))]
            font.draw(canvas, text, x, top, h)


def window_picture(name, spec, font, tmp):
    addon = os.path.join(bm.ROOT, "addons", spec["addon"])
    ui = os.path.join(addon, "data", "ui")
    pictures, region = [], {}
    for part, layout, prefix, box in spec.get("pictures", [(name, "gui_layout.hpp", "GUI", None)]):
        picture = to_png(os.path.join(ui, f"er315_{part}_gui_ca.paa"), os.path.join(tmp, f"{part}.png"))
        size = spec.get("size", picture.size)
        bx, by, bw, bh = box or (0, 0, *size)
        pictures.append((picture.resize((bw, bh), Image.LANCZOS), (bx, by)))
        regions, keys = macros(os.path.join(addon, layout))
        for r in regions:
            if r.endswith("_X"):
                x, y, w, h = (regions[f"{r[:-1]}{a}"] for a in "XYWH")
                region[r[len(prefix) + 1:-2].lower()] = [(bx + x * bw) / size[0], (by + y * bh) / size[1], w * bw / size[0], h * bh / size[1]]
    # Room for a battery that reaches out of the bottom of the picture (cut off again)
    canvas = Image.new("RGBA", (size[0], round(size[1] * 1.1)), (0, 0, 0, 0))
    for picture, place in pictures:
        canvas.alpha_composite(picture, place)
    for key, frame in spec.get("knobs", KNOBS).items():
        path = os.path.join(ui, "knobs", f"{frame}_ca.paa")
        if key not in region or not os.path.isfile(path):
            continue
        x, y, w, h = region[key]
        layer = to_png(path, os.path.join(tmp, frame + ".png")).resize((round(w * size[0]), round(h * size[1])), Image.LANCZOS)
        canvas.alpha_composite(layer, (round(x * size[0]), round(y * size[1])))
    window = canvas.crop((0, 0) + size)
    if "dialog" in spec:
        draw_lcd(window, font, os.path.join(addon, spec["dialog"]), region["display"], spec["values"])
    canvas = window
    if keys:
        kx, ky, kw, kh = region["keypad"]
        for key, (x, y, w, h) in keys.items():
            region[f"key:{key}"] = [kx + x * kw, ky + y * kh, w * kw, h * kh]
    return canvas, region


def centre(region, target, offset=(0, 0)):
    if isinstance(target, list):
        return target
    x, y, w, h = region[target]
    return [x + w / 2 + offset[0], y + h / 2 + offset[1]]


def build(name):
    spec = RADIOS[name]
    SCALE = spec.get("scale", globals()["SCALE"])  # noqa: N806
    with tempfile.TemporaryDirectory() as tmp:
        font = Lcd14(tmp)
        window, region = window_picture(name, spec, font, tmp)
    # Crop the window picture to the radio
    alpha = np.asarray(window)[:, :, 3] > 8
    ys, xs = np.nonzero(alpha.any(axis=1))[0], np.nonzero(alpha.any(axis=0))[0]
    box = (xs[0], ys[0], xs[-1] + 1, ys[-1] + 1)
    radio = window.crop(box)
    radio = radio.resize((round(radio.width * SCALE), round(radio.height * SCALE)), Image.LANCZOS)
    W, H = window.size

    def to_canvas(fx, fy):
        return (fx * W - box[0]) * SCALE + COLUMN, (fy * H - box[1]) * SCALE + top

    labels = []
    for side, line_y, heading, text, target, *offset in spec["labels"]:
        tx, ty = centre(region, target, offset[0] if offset else (0, 0))
        if isinstance(line_y, str):
            if line_y.startswith("gap:"):
                # Between the key's row and the row above it
                x, y, w, h = region["key:" + line_y[4:]]
                line_y = y - (y - max(r[1] + r[3] for k, r in region.items() if k.startswith("key:") and r[1] + r[3] <= y + 1e-6)) / 2
            else:
                line_y = centre(region, line_y)[1]
        labels.append((side, line_y, heading, text, tx, ty))
    heading_font, text_font = ImageFont.truetype(FONT_BOLD, 21), ImageFont.truetype(FONT, 17)
    text_height = lambda t: 26 + 21 * (t.count("\n") + 1)  # noqa: E731
    above = max([0] + [text_height(t) - ((ly * H - box[1]) * SCALE) + 10 for _, ly, _, t, _, _ in labels])
    below = max([0] + [((ly * H - box[1]) * SCALE) - radio.height + 16 for _, ly, _, _, _, _ in labels])
    top = round(max(above, 20))
    size = (radio.width + 2 * COLUMN, round(top + radio.height + max(below, 20)))
    # Headings and ink (text, lines) as masks, coloured per variant below
    headings, ink = Image.new("L", size), Image.new("L", size)
    draw_headings, draw_ink = ImageDraw.Draw(headings), ImageDraw.Draw(ink)
    for side, line_y, heading, text, tx, ty in labels:
        x, y = to_canvas(tx, ty)
        _, ly = to_canvas(0, line_y)
        edge = 12 if side == "left" else size[0] - 12
        # Heading and text above the line, at the outer edge
        anchor = "ls" if side == "left" else "rs"
        align = "left" if side == "left" else "right"
        lines = text.split("\n") if text else []
        base = ly - 8 - 21 * len(lines)
        draw_headings.text((edge, base), heading, font=heading_font, fill=255, anchor=anchor)
        for i, line in enumerate(lines):
            draw_ink.text((edge, base + 21 * (i + 1)), line, font=text_font, fill=255, anchor=anchor, align=align)
        # In the heading colour: black lines would vanish over the black radios
        draw_headings.line([(edge, ly), (x, ly), (x, y)], fill=255, width=LINE)
    os.makedirs(OUT, exist_ok=True)
    for suffix, (heading_color, ink_color) in VARIANTS.items():
        # Transparent, so the picture sits on the docs page's own background
        canvas = Image.new("RGBA", size, (0, 0, 0, 0))
        canvas.alpha_composite(radio, (COLUMN, top))
        for mask, color in ((ink, ink_color), (headings, heading_color)):
            layer = Image.new("RGBA", size, color)
            layer.putalpha(mask)
            canvas.alpha_composite(layer)
        path = os.path.join(OUT, f"{spec['out']}_controls{suffix}.png")
        canvas.save(path, optimize=True)
        print(path, canvas.size)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("radios", nargs="*", default=list(RADIOS))
    for name in parser.parse_args().radios:
        build(name)


if __name__ == "__main__":
    main()
