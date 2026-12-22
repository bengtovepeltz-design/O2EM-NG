# O2EM-NG

[![O2EM-NG Beta 5 v5.1.0 Christmas release poster: The Voice, a Christmas gift to the Videopac community, and OUT NOW](Docs/images/o2em-ng-v5.1.0-christmas-poster.png)](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.1.0)

A Windows x64, SDL3-based continuation of the original O2EM emulator for
Philips Videopac G7000 / G7400 and Magnavox Odyssey².

**Current published release: O2EM-NG Beta 5 v5.1.0 - The Voice Christmas Update (published 22 December 2026).**

Previous published release:
[O2EM-NG Beta 5 v5.0.2 - Licensing & Attribution Update](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.0.2).

v5.1.0 adds the included WAV-based **The Voice**, per-game Region Override,
ROM Edition metadata, G7000/G7400/Videopac+ compatibility guidance, the grouped
Game Data layout with Database ID/Box Art path and compatibility export, and an
About-page **Open O2EM-NG User Manual** button for the bundled PDF. The button
opens the local `Docs/O2EM-NG_User_Manual.pdf` beside the executable in the
Windows default PDF viewer (independent of the current working directory),
needs no internet, and shows a clear expected-path error if the PDF is missing
or cannot be opened; the selected game's Manual tab is unchanged. C7010 support
is complete and accepted by the project owner. Native Voice is separate and is
not integrated in v5.1.0.

The corrected screenshot/video matching is included: each game shows only its
own media, with or without an installed ROM, unlinked files are ignored, and
the official catalogue stays visible when `ROMS` is empty (red numbers mark
games whose ROM is not installed). The v5.1.0 package includes `BoxArt/`,
`Manuals/`, `SCREENSHOTS/`, `Voice/`, the corrected application manual, the
current databases (except the private `mycollection.db` and its
copies/sidecars), and the required documentation, licences, notices and
attribution.

**Documented release limitations:** the final production `Setup.exe` has not
been run through clean install/upgrade in a fully isolated Windows environment
or profile; its installation rules were verified with a unique-AppId test
harness on copied test data. The media/Voice redistribution basis is not
documented per file or folder; publication follows the project owner's
decision to proceed and is not a claim that a verified rights basis exists.
The owner-supplied AI-generated Christmas poster is release presentation
graphics only and does not replace credits or the media inventory.

## Release files and installation

The published GitHub release attachments are:

- `O2EM-NG-Beta-5-v5.1.0-Setup.zip` - contains `O2EM-NG-Beta-5-v5.1.0-Setup.exe`;
- `O2EM-NG-Beta-5-v5.1.0-Setup.exe` - the same installer offered separately;
- `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` - the corrected manual as a separate
  download; the same PDF is installed at `Docs\O2EM-NG_User_Manual.pdf`;
- `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` - SHA-256 checksums for the published
  attachments.

| Published file | Bytes | SHA-256 |
|---|---:|---|
| `O2EM-NG-Beta-5-v5.1.0-Setup.zip` | 331 153 218 | `95F003DD7E5D9C83882F57DAD3283CED2ACFFDED59B2AC77956DB568C3F066F6` |
| `O2EM-NG-Beta-5-v5.1.0-Setup.exe` | 331 610 355 | `F704212EE734156FAE2416DA32881963662B8FBB27933FCA6F52A39F5C0CFC2A` |
| `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` | 1 985 640 | `4A1B598B285FADC903BA5F39960DFB2E03A70B113A38CDCE830023E1940D677B` |
| `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` | 303 | `BDCBEBA104AB5BB78D562A6796CA54C3895553D0E3FCBFD40D5CB2F377A17649` |

The old portable `O2EM-NG-Beta-5-v5.1.0.zip` is **not** the published delivery
and is not uploaded as a release attachment.

1. Download `O2EM-NG-Beta-5-v5.1.0-Setup.zip` from the
   [v5.1.0 GitHub release](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.1.0)
   and extract it, then run the contained
   `O2EM-NG-Beta-5-v5.1.0-Setup.exe`. Alternatively download and run
   `O2EM-NG-Beta-5-v5.1.0-Setup.exe` directly.
2. The installer installs for the current user under
   `%LOCALAPPDATA%\Programs\O2EM-NG` without administrator rights. Existing
   v5.0.x installations upgrade in place.
3. Add your legally obtained BIOS files to `BIOS` and game ROMs to `ROMS`, then
   start `O2EM-NG.exe`.
4. The corrected manual is available inside the installation from **About >
   Open O2EM-NG User Manual** and can also be downloaded separately as
   `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf`.

Upgrading preserves the user game database and custom metadata, My Real
Collection records, favorites, ratings, play history, settings, ROMs, BIOS
files, personal media and save data. Program files, documentation, licence
texts and `Docs\O2EM-NG_User_Manual.pdf` are updated. For `BOXART`, `MANUALS`,
`SCREENSHOTS` and `Voice`, the installer adds missing bundled files but does
**not** overwrite an existing file with the same name; user additions with
other names are preserved.

## Check for updates

Settings > **CHECK UPDATES** checks the newest **publicly published** GitHub
release of O2EM-NG through the GitHub API and compares it with the compiled
application version. Draft releases are not returned by that API. When a newer
public release exists, **VIEW RELEASE** opens the GitHub release page in the
browser. Nothing is downloaded or installed automatically; installers and
manual downloads remain manual. The published v5.1.0 release is returned by the
update endpoint used by O2EM-NG.

## v5.1.0 Christmas release graphic

The owner-supplied, AI-generated Christmas release poster is shown at the top
of this README and at the top of the
[v5.1.0 GitHub release description](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.1.0).
The unchanged file is stored at
[`Docs/images/o2em-ng-v5.1.0-christmas-poster.png`](Docs/images/o2em-ng-v5.1.0-christmas-poster.png)
with origin and scope notes in
[`Docs/images/README.md`](Docs/images/README.md). It is release presentation
graphics, not bundled game media, and does not replace credits or the
rights-basis review for game artwork, manuals, screenshots or Voice samples.

- [Full project readme](Docs/readme.md)
- [v5.1.0 Release Notes](Docs/Release%20notes%20v5.1.0.md)
- [v5.1.0 Quick Start Guide](Docs/Beta_5_v5.1.0_Quick%20start%20guide.md)
- [Media and Voice distribution inventory](Docs/Media_Distribution_Inventory.md)
- [Changelog](Docs/CHANGELOG.md)
- [Project notes](Docs/Project.md)
- [Credits and acknowledgements](Docs/CREDITS.md)
- [Source provenance](Docs/SOURCE_PROVENANCE.md)
- [Third-party notices](Docs/THIRD_PARTY_NOTICES.md)
- [Licensing index](LICENSE)
- [Downloads](https://github.com/bengtovepeltz-design/O2EM-NG/releases)
- [Official website](https://o2em-ng.eu)

## Repository scope

The public repository contains the application source, legacy O2EM source, NG
emulation engines, Visual Studio files, required assets, build tools, licensing
information, public documentation and the official game catalogue.

The private local `Installer/`, `tests/`, `Backups/`, `Docs/Archive/`,
`Docs/Audit/`, `Docs/Reports/`, `dist/`, raw ROM/BIOS media and local workspace
state are not published. They remain fully functional on the owner's machine.
See [Docs/Development/README.md](Docs/Development/README.md) for the public-source
build dependencies.

The game media in `BoxArt/`, `Manuals/`, `SCREENSHOTS/` and `Voice/` is
included in the published release packages but is not tracked in Git; the media
rights record in `Docs/Media_Distribution_Inventory.md` must be reviewed for any
future redistribution. Public-source build inputs, the application manual PDF
and sources are in the repository; the owner-supplied Christmas poster is
tracked under `Docs/images/`.

## Licensing summary

O2EM-NG is not a single-licence repository:

- Original O2EM and O2EM-NG project code: **Clarified Artistic License**
  (`Docs/COPYRIGHTS.txt`).
- Portions of the Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP:
  adapted from MAME **BSD-3-Clause** source
  (`Docs/Licenses/LICENSE.MAME-BSD-3-Clause.txt`).
- SDL3, SDL3_image, SDL3_ttf, PDFium and the Microsoft VC++ runtime:
  their respective licences (`Docs/Licenses/`).

BIOS files, game ROMs and C7010/C7420 firmware are not distributed; users
supply their own. The v5.1.0 package media is subject to the distribution
rights record in `Docs/Media_Distribution_Inventory.md`.
