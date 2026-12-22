# O2EM-NG User Manual - source

This folder contains the reproducible source for the O2EM-NG Beta 5 v5.1.0
application manual at `Docs/O2EM-NG_User_Manual.pdf`. v5.1.0 is in development
and not released; the manual text marks that status. The existing
owner-supplied screenshots in `images/` are preserved from the v5.0.2 capture.

## Files

- `content.txt` - the manual text, chapter markers, tables, callouts and figure placements.
- `prepare_images.py` - reads the owner-supplied originals and writes processed copies to `images/`. Originals are never modified, moved or renamed.
- `build_manual.ps1` - builds `O2EM-NG_User_Manual.docx` and exports the PDF with Microsoft Word (COM). It also inserts the clickable contents, PDF bookmarks, header and page numbers.
- `images/` - processed copies of the supplied screenshots, logo and Xbox controller image.
- `O2EM-NG_User_Manual.docx` - generated editable intermediate.

## Rebuild

From the repository root, with Python and Pillow installed:

```
python Docs\manual\prepare_images.py
pwsh -NoProfile -ExecutionPolicy Bypass -File Docs\manual\build_manual.ps1
```

The second command requires a local Microsoft Word installation (Word 2016 or
later). No internet connection is required. The output is
`Docs\O2EM-NG_User_Manual.pdf`.

## Image provenance

Most originals are in the owner-supplied folder
`C:\Users\bengt\OneDrive\Skrivbord\o2em-ng manual`; the updated v5.1.0 Library,
Game Data, Settings and catalogue illustration screenshots are in the
owner-supplied folder `C:\Users\bengt\OneDrive\Skrivbord\o2em-ng v5.1.0 bilder`.
The script derives the logo from the startup screenshot and crops the chess
desktop capture, the Add Collection Entry dialog and the catalogue/red-number
illustration (left Game Library panel only) while preserving the originals.
Originals are never modified; no generated artwork is used.
