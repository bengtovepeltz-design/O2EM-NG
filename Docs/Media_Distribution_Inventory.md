# O2EM-NG Beta 5 v5.1.0 - Media and Voice Distribution Inventory

**Inventory date:** 22 December 2026
**Status:** Read-only inventory and rights-basis record. No original media was
altered, converted, moved, renamed or deleted. The media files themselves are
not staged or tracked in Git; raw media folders remain outside public source
history.

This document records the media and Voice files currently present in the
project working tree and the basis for including them in a v5.1.0 release
package. It does not itself grant or clear redistribution rights. The complete
list of files is the on-disk content of `BoxArt/`, `Manuals/`, `SCREENSHOTS/`
and `Voice/` at the inventory date.

## 1. Decision and release gate

The v5.1.0 package is prepared to include these four folders:

- `BoxArt/` -> `BOXART/`
- `Manuals/` -> `MANUALS/`
- `SCREENSHOTS/` -> `SCREENSHOTS/`
- `Voice/` -> `Voice/`

Inclusion in the package is a distribution decision separate from Git
tracking. Only the folder readmes (`BoxArt/readme.txt`, `Manuals/readme.txt`)
are tracked in Git; the media files and `Voice/` folder remain untracked and
ignored. They must not be added to Git merely because they are packaged.

**Documented rights limitation:** no per-folder or per-file licence, permission
or provenance manifest has been found for the commercial artwork, manuals,
captured gameplay visuals/videos or WAV voice samples. The redistribution
basis is therefore **not documented** for the material below. The project owner
approved publication of the v5.1.0 package on 22 December 2026; that decision
to proceed is not a verified rights basis and does not clear the material for
redistribution by others.

## 2. Inventory snapshot

| Folder | Files | Bytes | Approx. size | Notes |
|---|---:|---:|---:|---|
| `BoxArt/` | 1 054 | 110 573 950 | 105.45 MiB | Covers, index cards, screen GIFs, manual/instruction PDFs, one readme |
| `Manuals/` | 90 | 225 621 381 | 215.17 MiB | 89 PDF manuals plus one readme |
| `SCREENSHOTS/` | 80 | 34 483 785 | 32.89 MiB | Still captures, animated captures and MP4 clips plus one readme |
| `Voice/` | 287 | 4 624 268 | 4.41 MiB | 287 uppercase `.WAV` speech sample files |
| **Total** | **1 511** | **375 303 384** | **357.92 MiB** | Includes 3 text readmes |

### 2.1 BoxArt

| Extension | Files | Size (MiB) |
|---|---:|---:|
| `.jpg` | 798 | 67.70 |
| `.gif` | 160 | 0.91 |
| `.pdf` | 62 | 19.91 |
| `.png` | 32 | 16.85 |
| `.bmp` | 1 | 0.07 |
| `.txt` | 1 | < 0.01 |

Observed filename groups: 412 names containing `plastic`, 188 containing
`cardboard`, 66 containing `indexcard`, 191 containing `screen`, and 48
`_philips_manual.pdf` PDFs; further manual/instruction PDFs use title names
such as `amok_manual.pdf`, `tutankham_manual.pdf` and `PPP_manual.pdf`.
These names are descriptive only; they are not proof of who scanned, created
or owns each file.

Rights status: **basis not documented in the repository.** Box scans,
photographs, screen animations and instruction/manual PDFs are likely to
contain third-party artwork, packaging, text and game imagery belonging to
Philips, Magnavox, original publishers/developers or unknown contributors.
No permission letters, contributor grants or per-file source records were
found in the project tree.

### 2.2 Manuals

| Extension | Files | Size (MiB) |
|---|---:|---:|
| `.pdf` | 89 | 215.17 |
| `.txt` | 1 | < 0.01 |

Observed filename groups: 61 `_philips_manual.pdf` files, 25
`_imported_manual.pdf` files, and other title-based manual PDFs (for example
`c7010.pdf`, `amok_manual.pdf`, `chez_maxime_manual.pdf`,
`mr_roboto_manual.pdf` and homebrew/demo manual names). Some files appear to be
duplicates or alternate copies and some overlap by title with PDFs in
`BoxArt/`.

Rights status: **basis not documented in the repository.** Many are original
commercial console manuals; others are imported PDFs or homebrew/demo manuals
whose author permission is not recorded. No per-file rights basis or licence
text was found in `Manuals/`.

### 2.3 SCREENSHOTS

| Extension | Files | Size (MiB) |
|---|---:|---:|
| `.mp4` | 48 | 26.23 |
| `.png` | 21 | 6.36 |
| `.jpg` | 10 | 0.29 |
| `.txt` | 1 | < 0.01 |

All 79 media files use `*_screenshot_*` names. They are captures of emulated
game titles, including plain and Plus versions, C7010 and named/homebrew
titles.

Rights status: **basis not documented in the repository.** Even where a
capture was made by the project owner from emulation, the underlying game
visuals and any captured audio remain the property of their respective rights
holders. Earlier project documents state that v5.0.2 packages intentionally
did not bundle gameplay screenshots or videos; that earlier decision is
superseded for v5.1.0 by the package-content decision, but the rights position
has not yet been documented or cleared.

### 2.4 Voice

| Extension | Files | Size (MiB) |
|---|---:|---:|
| `.WAV` | 287 | 4.41 |

The files form a speech sample bank named by bank and address, from
`E480.WAV` through `EFA0.WAV` (for example 287 uppercase `.WAV` files). The
WAV-based `VoiceDevice` in `src/core_ng/audio/voice_device.cpp` reads them
from the `Voice` folder and mixes triggered samples with game audio.

Rights status: **basis not documented in the repository.** The repository
contains no author, generation method, source recording or licence statement
for these WAV files, and the `Voice/` folder contains no readme or licence
file. The owner must record whether the samples are project-created (and
under which licence) or derived from third-party material, and confirm the
right to redistribute them. This inventory makes no assumption either way.

### 2.5 Release presentation graphic (not bundled game media)

The file `Docs/images/o2em-ng-v5.1.0-christmas-poster.png` is an owner-supplied,
AI-generated Christmas release graphic provided for the v5.1.0 GitHub release
presentation. It is preserved byte-identically (2 744 128 bytes, SHA-256
`5EEBEF1EB43D23E4D8139F3ED166059E53CD2A7CCF1F0A08F30781D867B0D75A`) and is
documented in `Docs/images/README.md`.

This poster is **not** part of the `BoxArt/`, `Manuals/`, `SCREENSHOTS/` or
`Voice/` media inventory and is not bundled in the installer package. It does
not replace credits, licences, notices or any rights-basis record for game
artwork, manuals, screenshots, video or Voice samples, and it grants no rights
to third-party game material. Since the release and downloads were published on
22 December 2026, the poster is displayed at the top of the published GitHub
release description and public README.

## 3. Files deliberately outside the media-inclusion decision

- `BIOS/` and `Roms/`: user-supplied BIOS/firmware and game ROMs remain
  excluded from the package. They are outside this media-inclusion decision.
- `Gamedata/o2em-ng.db` and `Gamedata/catalogue.db` handling is covered by
  `Docs/Release packaging.md`; current databases are packaged according to the
  database rules, but `mycollection.db` and every copy, backup, export and
  SQLite sidecar remain private and excluded.
- `Extras/41_2_philips_manual.pdf` is outside the four folders and is not
  selected by the v5.1.0 manifest.
- `Docs/Audit/`, `Docs/Reports/`, `Tests/`, `$out/`, `Installer/` and backup
  folders are not package media sources.

## 4. Missing basis and documented rights limitation

The v5.1.0 package was published on 22 December 2026 by explicit project-owner
decision to proceed despite the following missing basis. That publication
decision is not a verified rights basis. The following would be required to
document a redistribution basis (or the folders would need to be removed from a
future package):

1. Written redistribution basis for each category in `BoxArt/` (covers,
   screen GIFs, index cards and manual/instruction PDFs).
2. Written redistribution basis for each manual in `Manuals/`, including
   original commercial manuals, imported manuals and homebrew/demo manuals.
3. Written rights position and, where required, permission for the gameplay
   still and video captures in `SCREENSHOTS/`.
4. Author/origin and licence or permission for the 287 WAV files in `Voice/`,
   plus confirmation that the package may ship them under the project's
   licence terms.
5. A record of any files that cannot be cleared so they can be excluded
   without modifying the originals.

No such basis is currently recorded in this repository. This document was
created without changing or converting any original media.
