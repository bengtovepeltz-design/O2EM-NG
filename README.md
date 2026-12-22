# O2EM-NG

A Windows x64, SDL3-based continuation of the original O2EM emulator for
Philips Videopac G7000 / G7400 and Magnavox Odyssey².

**Current published release: O2EM-NG Beta 5 v5.0.2 - Licensing & Attribution Update.**

**Prepared v5.1.0 GitHub release draft - not published.**

v5.1.0 is prepared as a GitHub release draft and has no publication date. It
adds the included WAV-based The Voice, per-game Region Override, ROM Edition
metadata, G7000/G7400/Videopac+ compatibility guidance, the grouped Game Data
layout with Database ID/Box Art path and compatibility export, and an About-page
**Open O2EM-NG User Manual** button for the bundled PDF. The button opens the
local `Docs/O2EM-NG_User_Manual.pdf` beside the executable in the Windows
default PDF viewer (independent of the current working directory), needs no
internet, and shows a clear expected-path error if the PDF is missing or cannot
be opened; the selected game's Manual tab is unchanged. The manual button and
the updated manual PDF were tested and approved by the project owner, including
the revised catalogue/red-number explanation and Figure 3A. C7010 support is
complete and accepted by the project owner. Native Voice is separate and is not
integrated in v5.1.0.

The corrected screenshot/video matching is included: each game shows only its
own media, with or without an installed ROM, unlinked files are ignored, and
the official catalogue stays visible when `ROMS` is empty (red numbers mark
games whose ROM is not installed). The v5.1.0 package includes `BoxArt/`,
`Manuals/`, `SCREENSHOTS/`, `Voice/`, the owner-approved application manual,
the current databases (except the private `mycollection.db` and its
copies/sidecars), and the required documentation, licences, notices and
attribution. Media distribution rights are inventoried in
[`Docs/Media_Distribution_Inventory.md`](Docs/Media_Distribution_Inventory.md);
the rights basis for the bundled media and Voice samples must be confirmed
before public release. Package inclusion is separate from Git tracking.

The release remains a draft pending (1) a run of the final production
`Setup.exe` in a fully isolated Windows environment/profile (the unique-AppId
test-harness checks are not a substitute) and (2) confirmation and recording
of the media/Voice redistribution basis. The owner's decision to include files
is not treated as verified rights documentation.

## v5.1.0 delivery files and installation

The prepared GitHub release attachments are:

- `O2EM-NG-Beta-5-v5.1.0-Setup.zip` - contains `O2EM-NG-Beta-5-v5.1.0-Setup.exe`;
- `O2EM-NG-Beta-5-v5.1.0-Setup.exe` - the same installer offered separately;
- `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` - the owner-approved manual as a
  separate download (the same PDF is installed at `Docs\O2EM-NG_User_Manual.pdf`);
- `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` - SHA-256 checksums for the published
  attachments.

The earlier portable `O2EM-NG-Beta-5-v5.1.0.zip` is **not** the published
delivery and is not uploaded as a release attachment.

To install when the release is available:

1. Download `O2EM-NG-Beta-5-v5.1.0-Setup.zip` from the GitHub release page and
   extract it, then run the contained `O2EM-NG-Beta-5-v5.1.0-Setup.exe`.
   Alternatively download and run `O2EM-NG-Beta-5-v5.1.0-Setup.exe` directly.
2. The installer installs for the current user under
   `%LOCALAPPDATA%\Programs\O2EM-NG` without administrator rights. Existing
   v5.0.x installations upgrade in place.
3. Add your legally obtained BIOS files to `BIOS` and game ROMs to `ROMS`, then
   start `O2EM-NG.exe`.
4. The manual is available inside the installation from **About > Open
   O2EM-NG User Manual** and can also be downloaded separately as
   `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf`.

Upgrading preserves the user game database and custom metadata, My Real
Collection records, favorites, ratings, play history, settings, ROMs, BIOS
files, personal media and save data. Program files, documentation, licence
texts and `Docs\O2EM-NG_User_Manual.pdf` are updated. For `BOXART`, `MANUALS`,
`SCREENSHOTS` and `Voice`, the installer adds missing bundled files but does
**not** overwrite an existing file with the same name.

**Note on the approved PDF manual:** the owner-approved manual still contains
generic references to a "portable ZIP package" in Chapter 3 (pages 8 and 10),
the application manual/media section (page 21) and media troubleshooting (page
31). The approved PDF is not modified; the published v5.1.0 delivery is the
`Setup.zip` containing `Setup.exe` / the separate `Setup.exe`, plus the
separate manual PDF. No separate portable ZIP is published for v5.1.0.

## Check for updates

Settings > **CHECK UPDATES** checks the newest **publicly published** GitHub
release of O2EM-NG through the GitHub API and compares it with the compiled
application version. Draft releases are not included by the API. When a newer
public release exists, **VIEW RELEASE** opens the GitHub release page in the
browser. Nothing is downloaded or installed automatically; installers and
manual downloads remain manual. While v5.1.0 is a draft, public update checks
continue to see the current published release, v5.0.2.

## v5.1.0 Christmas release graphic

An owner-supplied, AI-generated Christmas release poster is stored unchanged at
[`Docs/images/o2em-ng-v5.1.0-christmas-poster.png`](Docs/images/o2em-ng-v5.1.0-christmas-poster.png)
and is used at the top of the draft GitHub release description. Its origin and
scope are documented in
[`Docs/images/README.md`](Docs/images/README.md). It is release presentation
graphics, not bundled game media, and it does not replace credits or the
rights-basis review for game artwork, manuals, screenshots or Voice samples.
Because the poster says **OUT NOW**, it is not displayed in this public README
while the release remains an unpublished draft; it will be shown here when the
release and downloads are actually published.

- [Full project readme](Docs/readme.md)
- [v5.1.0 Release Notes (release draft - not published)](Docs/Release%20notes%20v5.1.0.md)
- [v5.1.0 Quick Start Guide (release draft - not published)](Docs/Beta_5_v5.1.0_Quick%20start%20guide.md)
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

The private local `Installer/` and `tests/` directories, `Backups/`,
`Docs/Archive/`, `Docs/Audit/`, `Docs/Reports/`, `dist/`, raw ROM/BIOS media and
local workspace state are not published. They remain fully functional on the
owner's machine. See
[Docs/Development/README.md](Docs/Development/README.md) for the public-source
build dependencies.

The game media in `BoxArt/`, `Manuals/`, `SCREENSHOTS/` and `Voice/` is
included in the release packages but is not tracked in Git; the media rights
review in `Docs/Media_Distribution_Inventory.md` must be completed before any
public release. Public-source build inputs and the approved manual PDF are in
the repository; the owner-supplied Christmas poster is tracked under
`Docs/images/`.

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
