"""Prepare manual images for the O2EM-NG user manual.

Reads the owner-supplied originals from the Desktop folders and writes processed
copies into Docs/manual/images. Originals are never modified. The v5.1.0 folder
supplies the updated Library, Game Data and Settings screenshots; unchanged
screens keep their original v5.0.2/Acrobat-era owner-supplied sources.
"""

import os
from PIL import Image, ImageDraw

SRC = r"C:\Users\bengt\OneDrive\Skrivbord\o2em-ng manual"
SRC_V510 = r"C:\Users\bengt\OneDrive\Skrivbord\o2em-ng v5.1.0 bilder"
DST = r"D:\Project\O2EM-NG\Docs\manual\images"

os.makedirs(DST, exist_ok=True)

SHOTS = {
    # v5.1.0 owner-supplied screenshots (Library, Game Data and Settings).
    "library.png": (SRC_V510, "2026-12-22 _ 10.25.32 - O2EM-NG Beta 5 - v5.1.0.png"),
    # Owner-supplied illustration of the official catalogue with red numbers
    # when ROMS is empty; cropped to the catalogue list only so the obsolete
    # wrong media counters in the original capture are not shown.
    "catalog_red.png": (SRC_V510, "2026-12-22 _ 11.34.00 - O2EM-NG Beta 5 - v5.1.0.png"),
    "game_data_view.png": (SRC_V510, "2026-12-22 _ 10.26.14 - O2EM-NG Beta 5 - v5.1.0.png"),
    "game_data_edit.png": (SRC_V510, "2026-12-22 _ 10.25.48 - O2EM-NG Beta 5 - v5.1.0.png"),
    "settings.png": (SRC_V510, "2026-12-22 _ 10.27.06 - O2EM-NG Beta 5 - v5.1.0.png"),
    # Preserved v5.0.2 owner-supplied screenshots for screens unchanged in this set.
    "import_center.png": (SRC, "2026-11-24 _ 08.46.42 - O2EM-NG Beta 5 - v5.0.2.png"),
    "manual_tab.png": (SRC, "2026-11-24 _ 08.46.55 - O2EM-NG Beta 5 - v5.0.2.png"),
    "about.png": (SRC, "2026-11-24 _ 08.48.06 - O2EM-NG Beta 5 - v5.0.2.png"),
    "collection.png": (SRC, "2026-11-24 _ 08.48.19 - O2EM-NG Beta 5 - v5.0.2.png"),
    "collection_add.png": (SRC, "2026-11-24 _ 08.48.32 - O2EM-NG Beta 5 - v5.0.2.png"),
    "splash.png": (SRC, "2026-11-24 _ 09.26.37 - O2EM-NG Beta 5 - v5.0.2.png"),
    "chess.png": (SRC, "2026-11-10 _ 10.04.07 - O2EM-NG.png"),
    "gameplay.png": (SRC, "4153d984-a3d2-4465-a534-aa0c5dcc7e43.png"),
}

for name, (source_dir, source) in SHOTS.items():
    path = os.path.join(source_dir, source)
    if not os.path.exists(path):
        print("missing:", path)
        continue
    im = Image.open(path).convert("RGB")
    if name == "chess.png":
        # The original is a full desktop capture. Crop to the emulator window
        # only, so the manual does not show unrelated desktop windows.
        im = im.crop((160, 60, 1759, 1019))
    if name == "collection_add.png":
        # Focus on the dialog itself; the background already appears in
        # Figure 10 and the un-cropped dialog text is too small on A4.
        im = im.crop((711, 291, 1664, 966))
    if name == "catalog_red.png":
        # Crop to the left Game Library catalogue panel only. This preserves the
        # original pixels showing the catalogue and red missing-ROM numbers and
        # excludes the obsolete, incorrect media counters from the full capture.
        im = im.crop((14, 232, 450, 1034))
    # Keep the full window; scale down for a sensible PDF size (still > 200 dpi at 17 cm).
    if im.width > 1700:
        im = im.resize((1700, round(im.height * 1700 / im.width)), Image.LANCZOS)
    im.save(os.path.join(DST, name), optimize=True)
    print("wrote", name, im.size)

# Logo: circular crop from the splash screenshot, transparent outside the badge.
splash = Image.open(os.path.join(*SHOTS["splash.png"])).convert("RGB")
# Circle measured on the 1920x1080 splash: centre (960, 430), radius ~172.
cx, cy, r = 960, 430, 172
crop = splash.crop((cx - r, cy - r, cx + r, cy + r)).convert("RGBA")
mask = Image.new("L", crop.size, 0)
draw = ImageDraw.Draw(mask)
draw.ellipse((1, 1, crop.width - 2, crop.height - 2), fill=255)
crop.putalpha(mask)
crop = crop.resize((688, 688), Image.LANCZOS)
crop.save(os.path.join(DST, "logo.png"), optimize=True)
print("wrote logo.png", crop.size)

# Xbox controller: keep the white background, just normalise to a square.
pad = Image.open(os.path.join(SRC, "microsoft-xbox-one-wl-controller-1639039737.jpg")).convert("RGB")
pad = pad.resize((600, 600), Image.LANCZOS)
pad.save(os.path.join(DST, "xbox_controller.png"), optimize=True)
print("wrote xbox_controller.png", pad.size)
