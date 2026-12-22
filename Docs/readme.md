# O2EM-NG

![O2EM-NG](../assets/O2EM-NG_Header.png)

A Windows x64, SDL3-based continuation of the original O2EM emulator for
Philips Videopac G7000 / G7400 and Magnavox Odyssey².

**Current published release: Beta 5 / v5.1.0 - The Voice Christmas Update
(published 22 December 2026).** Previous published releases include
[v5.0.2 (Beta 5) Licensing & Attribution Update](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.0.2)
and [v5.0.1 (Beta 5)](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.0.1).

Beta 5 / **v5.1.0** adds the included WAV-based The Voice, per-game Region
Override, ROM Edition metadata, G7000/G7400/Videopac+ compatibility guidance,
the grouped Game Data layout with Database ID/Box Art path and compatibility
export, and the About-page **Open O2EM-NG User Manual** button for the bundled
PDF manual. C7010 support is complete and accepted by the project owner; Native
Voice is separate and not integrated. See
[v5.1.0 Release Notes](Release%20notes%20v5.1.0.md) and
[v5.1.0 Quick Start](Beta_5_v5.1.0_Quick%20start%20guide.md).

**Documented release limitations:** the final production `Setup.exe` has not
been run through clean install/upgrade in a fully isolated Windows environment
or profile; its installation rules were verified with a unique-AppId test
harness on copied test data. The media/Voice redistribution basis is not
documented per file or folder; publication follows the project owner's
decision to proceed and is not a claim that a verified rights basis exists.

[![O2EM-NG Beta 5 v5.1.0 Christmas release poster](images/o2em-ng-v5.1.0-christmas-poster.png)](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.1.0)

[Downloads](https://github.com/bengtovepeltz-design/O2EM-NG/releases) |
[v5.1.0 Release](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.1.0) |
[v5.1.0 Quick start](Beta_5_v5.1.0_Quick%20start%20guide.md) |
[v5.0.2 Quick start](Beta_5_v5.0.2_Quick%20start%20guide.md) |
[Media distribution inventory](Media_Distribution_Inventory.md) |
[Changelog](CHANGELOG.md) |
[Credits](CREDITS.md) |
[Source provenance](SOURCE_PROVENANCE.md) |
[Third-party notices](THIRD_PARTY_NOTICES.md) |
[Project notes](Project.md)

## What's new in v5.1.0 (published 22 December 2026)

- **The Voice (WAV-based):** optional speech samples from the `Voice` folder,
  mixed with game audio. Settings has an Enabled checkbox, Voice Volume
  (0/20/40/60/80/100%) and a loaded-sample status. The existing WAV-based
  The Voice is included; its raspy synthesized character is accepted and is
  not a release blocker. Native Voice is separate and not integrated.
- **Per-game Region Override:** choose Global, PAL or NTSC for an individual
  game. It applies at launch and never changes the saved global region. The
  G7400 hardware profile remains PAL.
- **ROM Edition metadata:** Other / Unknown, Videopac - Europe, Odyssey² - USA
  and Odyssey - Brazil.
- **Console compatibility guidance:** G7000/G7400/Videopac+ metadata, G7000
  and G7400 compatibility indicators and BIOS guidance.
- **Media matching:** screenshots and videos are matched per game from its
  stable catalogue/file identity, whether or not the ROM file is installed;
  unlinked files are ignored, counters count only matched media, and the
  official catalogue remains visible when `ROMS` is empty (red numbers mark
  games without an installed ROM).
- **Game Data:** grouped GAME INFORMATION / COMPATIBILITY / ADDITIONAL
  INFORMATION fields, fixed GAME IDENTITY block with Database ID, resolved Box
  Art file and full path, mouse-wheel scrolling, RESET COMPAT. and
  EXPORT COMPAT. (`GAMEDATA/console_overrides.csv`).
- **Application manual:** the About page button **Open O2EM-NG User Manual**
  opens `Docs/O2EM-NG_User_Manual.pdf` relative to the executable in the
  Windows default PDF viewer, independent of the current working directory. It
  needs no internet. If the PDF is missing, a dialog shows the expected full
  path and a reinstall/place hint; if the default viewer cannot be launched, a
  separate dialog shows the path and suggests checking the PDF viewer
  association. The game Manual tab is unchanged and still opens the selected
  game's own manual. The corrected manual explains that `Setup.zip` contains
  the installer, describes the separate Setup.exe and manual PDF downloads,
  and includes the catalogue/red-number explanation and Figure 3A. It is
  published both in the installer and as the separate
  `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` attachment.
- **v5.1.0 delivery files:** the published GitHub release attachments are
  `O2EM-NG-Beta-5-v5.1.0-Setup.zip` (contains
  `O2EM-NG-Beta-5-v5.1.0-Setup.exe`), `O2EM-NG-Beta-5-v5.1.0-Setup.exe`
  (the same installer separately), `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf`
  (the corrected manual separately; the same PDF is installed at
  `Docs\O2EM-NG_User_Manual.pdf`) and
  `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt`. The earlier portable
  `O2EM-NG-Beta-5-v5.1.0.zip` is **not** the published delivery and is not
  uploaded as a release attachment. The package rules include `BoxArt/`,
  `Manuals/`, `SCREENSHOTS/`, `Voice/`, the corrected application manual, the
  current databases except private `mycollection.db` and sidecars, and required
  docs/licences/notices. Media distribution rights are inventoried in
  [Media_Distribution_Inventory.md](Media_Distribution_Inventory.md); no
  per-file or per-folder redistribution basis is documented, and publication
  follows the project owner's decision to proceed without constituting verified
  rights clearance. The owner has closed further investigation of potentially
  missing screenshots; not every media file is claimed to be individually
  verified.
- **CHECK UPDATES:** Settings > **CHECK UPDATES** checks the newest publicly
  published GitHub release through the GitHub API and compares it with the
  compiled version; drafts are not returned by that API. When a newer public
  release exists, **VIEW RELEASE** opens its GitHub release page in the
  browser. Nothing is downloaded or installed automatically. The published
  v5.1.0 release is returned by the update endpoint used by O2EM-NG.
- **Christmas release graphic:** the owner-supplied, AI-generated poster is
  stored unchanged at
  [images/o2em-ng-v5.1.0-christmas-poster.png](images/o2em-ng-v5.1.0-christmas-poster.png)
  and is shown in this project documentation and at the top of the published
  GitHub release description; origin and scope are documented in
  [images/README.md](images/README.md). It does not replace credits or the
  rights-basis record for game media.

## What was new in v5.0.2

- **Original O2EM notices:** restored the exact O2EM copyright notice and added
  the Clarified Artistic License section 3 modification notices to modified
  O2EM-derived files.
- **MAME notices:** added the complete BSD 3-Clause notice, copyright holders
  and disclaimer for the adapted i8244/i8245 VDC and EF9340/EF9341 VPP
  portions.
- **Third-party notices:** added the SDL3_ttf licence, a Microsoft Visual C++
  runtime notice and a consolidated `THIRD_PARTY_NOTICES.md`.
- **Source provenance:** added `SOURCE_PROVENANCE.md` with component-level
  origins, licences, upstream revisions and open questions.
- **Credits:** added `CREDITS.md` as the canonical credits source and expanded
  the application About, Credits and Special Thanks pages.
- **Website:** added a dedicated Credits page to the official website.
- **Packaging:** the installer and portable package now include the notices,
  provenance and credits documents.

The NG emulation engines, C7010 support, audio, video, timing, input, databases
and collections are unchanged in this licensing update. Existing v5.0.0 and
v5.0.1 installations upgrade in place and preserve user data.

## What's new in Beta 5

- **New NG emulation core**: new MCS48 CPU, unified machine scheduler and
  timebase, new i8244/i8245 VDC, and G7000/Odyssey² convergence.
- **G7400/Videopac+ support**: EF9340/EF9341/VPP device, Plus title
  compatibility and corrected static-character orientation.
- **New NG audio device** and compatibility/regression improvements.
- **C7010 Chess as NG special hardware**, with the external NSC800 module
  attached to the NG machine.
- Existing frontend, library, database, settings and controller workflows are
  preserved.

Beta 5 v5.0.0 introduced the NG architecture. Its Windows 95-style window,
UTF-8 media paths and C7010 support are retained in v5.0.2, along with the
renamed My Real Collection page and the v5.0.1 UI improvements. v5.1.0 adds
the v5.1.0 items listed above on the same NG core.

## Features

- Windows 95-style frontend: custom title bar and menu bar, framed banner,
  beveled gray panels and classic 3D buttons.
- Game Library, launcher, favorites and editable game information.
- **My Real Collection**: a separate page and database for your own physical Videopac
  games, with per-component conditions (cartridge / box / manual), a wanted
  list, search, sorting and CSV export.
- Library side panels: Library Folders (open the ROMs, Box Art, Screenshots,
  Manuals and BIOS folders) and live Collection Statistics.
- Integrated Cover / Media viewer with still images, animated GIF and silent
  looping MP4 playback, and per-item media deletion to the Recycle Bin.
- The Voice WAV-based speech samples with Enabled and Voice Volume controls in
  Settings, and per-game Region Override plus ROM Edition metadata in Game Data.
- Application user manual opened from the About page via **Open O2EM-NG User
  Manual**; the separate Manual tab still previews and opens the selected game's
  own PDF manual.
- Supplied SQLite game catalogue with titles, descriptions and metadata. Recognized
  ROMs such as `vp_01.bin` populate the library with the matching information,
  and the Videopac number shows whether the ROM is installed.
- Import Center for user-supplied ROMs, box art, PDF manuals and screenshots.
- SDL3 video, audio, keyboard, mouse and Xbox-compatible controller support.
- Fullscreen/windowed operation, Settings, Auto/PAL/NTSC region selection, and
  per-game Region Override (Global/PAL/NTSC) in Game Data.
- Two-controller gameplay and in-game controller-port swapping.

Navigation: Library, Edit Game Data, Import Center, Manual, Settings, About and
My Real Collection.

Game ROMs, BIOS/firmware and C7010/C7420 firmware are not distributed; users
supply their own. The v5.1.0 package rules include the supplied catalogue,
`BoxArt/`, `Manuals/`, `SCREENSHOTS/`, `Voice/`, the application user manual
and the required documentation/licences. The private `GAMEDATA/mycollection.db`
and its copies, backups, exports and SQLite sidecars are never packaged. Media
distribution rights are inventoried in
[Media_Distribution_Inventory.md](Media_Distribution_Inventory.md); no per-file
or per-folder redistribution basis is documented. Publication follows the
project owner's decision to proceed and is not a claim of verified rights
clearance. Package inclusion does not automatically make media Git-tracked.

## Getting started

1. Download `O2EM-NG-Beta-5-v5.1.0-Setup.zip` from the
   [v5.1.0 GitHub release](https://github.com/bengtovepeltz-design/O2EM-NG/releases/tag/v5.1.0)
   and extract it, then run the contained `O2EM-NG-Beta-5-v5.1.0-Setup.exe`.
   Alternatively download and run `O2EM-NG-Beta-5-v5.1.0-Setup.exe` directly.
   The installer installs for the current user under
   `%LOCALAPPDATA%\Programs\O2EM-NG` without administrator rights; existing
   v5.0.x installations upgrade in place.
2. Add your compatible console BIOS to `BIOS` and games to `ROMS`.
3. Run `O2EM-NG.exe`, select the console BIOS in Settings and choose a game.
4. Bundled artwork, manuals, screenshots and Voice samples are already in their
   folders in the v5.1.0 package; add or replace your own through the Import
   Center or by placing matching files in the folders. Existing user media is
   not overwritten by the installer.
5. Open the application manual from the About page with **Open O2EM-NG User
   Manual** (it opens the local `Docs\O2EM-NG_User_Manual.pdf`). The same
   corrected manual is available separately as
   `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf`. Use the Manual tab for the selected
   game's own manual.

The old portable `O2EM-NG-Beta-5-v5.1.0.zip` is not the published v5.1.0
delivery and is not uploaded as a release attachment. The release uses the
installer (`Setup.zip` containing the same `Setup.exe`, or `Setup.exe`
separately). The installer package includes SDL3, SDL3_image, SDL3_ttf, PDFium
and the required Microsoft C++ runtime DLLs beside the executable. Windows
system runtime components are still required.

When upgrading with the installer, existing files in `BOXART`, `MANUALS`,
`SCREENSHOTS` and `Voice` are preserved and missing bundled files are added;
program files, documentation, licence texts and `Docs\O2EM-NG_User_Manual.pdf`
are updated. The user game database and custom metadata, My Real Collection,
favorites, ratings, play history, settings, ROMs, BIOS and personal media are
preserved on upgrade.

### C7010 Chess

In addition to the console BIOS, supply:

```text
BIOS/C7010/c7010_z80.bin   (8 KiB module firmware)
ROMS/vp_C7010.bin         (chess cartridge)
```

Start with **1 -> Y/YES -> 2** to play white at beginner level 2, then enter a move
such as **E2-E4** and press Enter. **N/NO** selects black and reverses the board.
Level **1** is tournament mode, not the easiest level; longer thinking time there
is expected. Exact hardware timing has not been established.

## Controls

| Action | Keyboard | Xbox-compatible controller |
| --- | --- | --- |
| Select in frontend | Enter | A |
| Navigate frontend | Arrow keys | D-pad / left stick |
| Reset game | F5 | B |
| Return from game to frontend | Esc | Back / View |
| Swap joystick ports | - | Y |

Chess setup and moves use the keyboard. Keyboard Y/YES and controller Y have different roles.

## Beta testing

For v5.1.0, please test the WAV-based The Voice (with samples present in
`Voice/`, Enabled on/off and volume), per-game Region Override and its effect
on launch without changing the global setting, ROM Edition and compatibility
fields in Game Data, Game Data mouse-wheel scrolling and compatibility export,
and the About-page **Open O2EM-NG User Manual** button (including a missing-PDF
check; the button and updated manual PDF were reviewed and owner-approved).
Also test media matching with and without installed ROMs, image/video counters
and the official catalogue/red missing-ROM markings when `ROMS` is empty,
including VP60. Test the new local package candidates with copied test data;
the final production installer has not been run in a fully isolated Windows
environment/profile and the media/Voice redistribution basis is not documented
per file or folder; publication follows the owner's decision to proceed and is
not a claim of verified rights clearance. C7010 support
is owner-accepted; longer chess games, captures, castling, en passant, promotion
and both colours remain useful regression checks. Ordinary-game regression
testing is welcome. Earlier releases were tested with games including Gunfighter,
Atlantis, Golf, Munchkin and Bowling-Basketball; this is not a fresh compatibility
certification for every title in Beta 5. Four in 1 Row remains a previously
recorded issue pending retest.

Reports should include version, Windows version, game/ROM name, console BIOS,
region, startup choices, exact moves or reproduction steps, and screenshots/video.
Do not attach BIOS or ROM files. Use [GitHub issues](https://github.com/bengtovepeltz-design/O2EM-NG/issues)
or the community beta discussion.

## Building and packaging

Open the Visual Studio solution/project and build **Release | x64**. SDK paths
currently refer to the developer's installed SDL libraries; adjust them for your machine.
The v5.1.0 manifest and packaging rules in `tools/` select the versioned package
content: explicit program/document/licence files, the media content folders
`BoxArt/`, `Manuals/`, `SCREENSHOTS/` and `Voice/`, the application manual PDF,
the current databases except private `mycollection.db`, and required notices.
The current `Gamedata/o2em-ng.db` (SHA-256
`05C6C4DFE9CB2129B7ECCEAE7A0632DBF24603B6AA540B767AAF4A96CE6B0529`) is the
approved v5.1.0 seed and populates both `GAMEDATA/o2em-ng.db` and
`GAMEDATA/catalogue.db`. Local Debug x64 and Release x64 test builds with the
media-matching correction were packaged in separate work/output directories
under `D:\Project\O2EM-NG-ReleaseWork\`; the existing `x64\Debug`,
`x64\Release`, `dist` and `Installer\Output` remain preserved. The published
release attachments are `O2EM-NG-Beta-5-v5.1.0-Setup.zip` (containing the
installer), the identical separate `O2EM-NG-Beta-5-v5.1.0-Setup.exe`,
`O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` (corrected manual, same PDF as
installed) and `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt`. The old portable
`O2EM-NG-Beta-5-v5.1.0.zip` and earlier installer candidates are not for
publication. Private configuration (`mycollection.db` and sidecars), ROMs and
BIOS are never copied.

See [Release packaging](Release%20packaging.md) for file selection, conflict policy
and installer building. Debug builds do not create distribution packages. Detailed
C7010 tracing is opt-in with the build definition `O2EM_C7010_TRACE=1`.

## Credits and licensing

O2EM-NG builds on the original O2EM work by **Daniel Boris, Andre de la Rocha and
Arlindo M. de Oliveira**, with historical contributions and technical references
from **Mark Guttenbrunner (Manopac)**, **Sören Gust** and others.

O2EM-NG project direction, independently developed NG components, frontend,
library, collection management, C7010 support, testing and packaging:
**Bengt-Ove Peltz**.

Parts of the Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP implementations
are adapted from MAME's BSD-3-Clause source code. MAME copyright holders for the
referenced files: **Peter Trauner, Wilbert Pol and hap**, with additional
acknowledgement to **Kevin Horton**. MAME is not affiliated with O2EM-NG and
does not endorse it.

Canonical documents:

- [Credits](CREDITS.md)
- [Source provenance](SOURCE_PROVENANCE.md)
- [Third-party notices](THIRD_PARTY_NOTICES.md)
- [COPYRIGHTS.txt](COPYRIGHTS.txt) — Clarified Artistic License and original
  O2EM notice
- [Licences](Licenses/) — full third-party licence texts

O2EM-NG is not a single-licence repository: original O2EM/O2EM-NG code, adapted
MAME portions and third-party libraries have different applicable terms. See the
repository root `LICENSE` index.

BIOS files, game ROMs and C7010/C7420 firmware are not distributed; users supply
their own legally obtained files. The v5.1.0 release package includes the media
folders `BoxArt/`, `Manuals/`, `SCREENSHOTS/` and `Voice/`; their distribution
rights are recorded in
[Media_Distribution_Inventory.md](Media_Distribution_Inventory.md). No per-file
or per-folder redistribution basis is documented; publication follows the
project owner's decision and is not a claim of verified rights clearance. Game
titles, artwork, manuals, gameplay visuals and voice samples remain subject to
their respective rights holders. The owner-supplied AI-generated Christmas
release graphic is documented separately in
[images/README.md](images/README.md) and does not replace credits or those
rights records.
