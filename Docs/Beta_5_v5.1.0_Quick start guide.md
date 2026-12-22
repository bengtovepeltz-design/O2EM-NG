# O2EM-NG Beta 5 - v5.1.0 Quick Start Guide (GitHub release draft - not published)

**Status: prepared GitHub release draft under tag `v5.1.0` - not published.**
This guide covers the **Beta 5 / v5.1.0** release draft. The currently published
release is **Beta 5 / v5.0.2**. v5.1.0 has no publication date. The
manual-opening button and updated manual PDF, including the catalogue/red-number
explanation and cropped illustration, were reviewed and approved by the project
owner. The release remains a draft pending: (1) a run of the final production
`O2EM-NG-Beta-5-v5.1.0-Setup.exe` in a fully isolated Windows environment or
profile (the test harness is not a substitute), and (2) documentation of the
media/Voice redistribution basis; the owner's inclusion decision is not a
rights clearance. The old portable `O2EM-NG-Beta-5-v5.1.0.zip` is not the
published delivery.

## What's new in v5.1.0

- **The Voice (WAV-based):** optional speech samples from the `Voice` folder
  are mixed with game audio. Settings provides an Enabled checkbox, Voice
  Volume (0, 20, 40, 60, 80 or 100 percent) and a loaded-sample status. The
  existing WAV-based voice has a raspy synthesized character, which is accepted
  and is not a release blocker. Native Voice is separate and not integrated.
- **Per-game Region Override:** in Game Data choose Global, PAL or NTSC for one
  game. It applies at launch and never changes the saved global Region Mode.
  G7400 remains PAL; an NTSC request is shown as a request.
- **ROM Edition metadata:** Other / Unknown, Videopac - Europe, Odyssey² - USA
  and Odyssey - Brazil.
- **Compatibility guidance:** G7000/G7400/Videopac+ compatibility fields and
  BIOS guidance in Game Information/Game Data.
- **Media matching:** each game shows only its own screenshots and videos,
  whether or not its ROM is installed; unlinked files are ignored and media
  counters count only matched items. The official catalogue remains visible with
  an empty `ROMS` folder; red numbers mark games whose ROM is not installed.
- **Game Data:** fixed GAME IDENTITY block with Database ID, Videopac No., ROM
  File, resolved Box Art File and full path; grouped fields; mouse-wheel
  scrolling; RESET COMPAT. and EXPORT COMPAT.
- **Application manual:** on the About page, click **Open O2EM-NG User
  Manual**. It opens `Docs\O2EM-NG_User_Manual.pdf` beside `O2EM-NG.exe` in
  the Windows default PDF viewer, independent of the current working directory.
  No internet is required. If the PDF is missing, a dialog shows the expected
  full path and a reinstall/place hint; if the viewer cannot be launched, a
  separate dialog shows the path and suggests checking the PDF viewer
  association. The game Manual tab still opens the selected game's own PDF
  manual and is unchanged.
- **Bundled package content:** the prepared v5.1.0 release package includes
  `BoxArt/`, `Manuals/`, `SCREENSHOTS/`, `Voice/`, the approved application
  manual PDF, the current databases except private `mycollection.db` and
  sidecars, and required documentation, licence texts, notices and attribution.
- C7010 Chess Module support is complete and accepted by the project owner.

## Installation

When the v5.1.0 release is published:

1. Download `O2EM-NG-Beta-5-v5.1.0-Setup.zip` from the GitHub release page and
   extract it to a temporary folder. Run the contained
   `O2EM-NG-Beta-5-v5.1.0-Setup.exe`. Alternatively download and run
   `O2EM-NG-Beta-5-v5.1.0-Setup.exe` directly. The installer installs for the
   current user under `%LOCALAPPDATA%\Programs\O2EM-NG` without administrator
   rights; existing v5.0.x installations upgrade in place.
2. Place your compatible, legally obtained console BIOS in the **BIOS** folder.
3. Place your game ROMs in **ROMS** and select the matching console BIOS in
   Settings.
4. Run **O2EM-NG.exe**. The frontend uses its local database and lists your
   games. Bundled artwork, manuals, screenshots and Voice samples are already
   in their folders when supplied by the package.
5. Open this application manual from **About > Open O2EM-NG User Manual** (the
   same owner-approved PDF is installed at `Docs\O2EM-NG_User_Manual.pdf`). It
   can also be downloaded separately as
   `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf`. Use the **Manual** tab for a
   selected game's own manual.

The release attachments also include
`O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` with SHA-256 checksums for `Setup.zip`,
`Setup.exe` and the separate manual PDF. The old portable
`O2EM-NG-Beta-5-v5.1.0.zip` is **not** the published delivery.

**Approved PDF manual note:** the owner-approved PDF manual still contains
generic "portable ZIP package" references in Chapter 3 on pages 8 and 10, in
the application-manual/media section on page 21 and in media troubleshooting on
page 31. The PDF is not modified; for v5.1.0 use the `Setup.zip` containing
`Setup.exe` (or the separate `Setup.exe`) and the separate manual PDF as
described here.

Example console BIOS filenames:

```text
BIOS/G7000.bin
BIOS/G7400.bin
BIOS/Odyssey2.bin
```

The Import Center can add or replace box art, PDF manuals and screenshots.
Descriptive names help keep media organized: for example `vp_01.bin`,
`01.jpg` and `01_manual.pdf`. Check the selected game's information after
importing; naming alone is not a guarantee that every file will be identified
correctly.

## The Voice setup

1. Open **Settings** and find the **THE VOICE** group.
2. Confirm that **Enabled** is ticked and choose **Voice Volume** (0% to 100%).
3. Check the status: `Voice samples: N loaded` means WAV files were found in
   `Voice`; `Voice samples: not installed` means none were found.
4. Start a title that uses The Voice. The catalogue's **Voice Module** field
   and the Library's Voice badge indicate supported titles.

The bundled WAV samples (287 files in `Voice/`) are part of the v5.1.0 package
preparation. The WAV-based voice's raspy synth character is accepted for
v5.1.0; Native Voice is separate and not integrated.

## Per-game Region Override and Game Data

1. Select a game and open **Edit Game Data**.
2. In the **COMPATIBILITY** group, the **The Voice Supported**, **Videopac+**,
   **G7000 Compatible**, **G7400 Compatible** and **Enhanced Plus Graphics**
   fields use Yes/No choices.
3. The **ROM Edition / Region** row has two choice boxes: click the edition box
   to cycle Other / Unknown, Videopac - Europe, Odyssey² - USA and Odyssey -
   Brazil; click the Region Override box to cycle Global, PAL and NTSC.
4. Save. The per-game region is used for that launch only and never changes
   the saved global region. G7400 stays PAL; an NTSC request is displayed as a
   request.
5. **RESET COMPAT.** clears the compatibility/Videopac+ overrides and returns
   Region Override to Global, leaving The Voice Supported and ROM Edition.
6. **EXPORT COMPAT.** writes saved console-compatibility overrides to
   `GAMEDATA\console_overrides.csv`.
7. The Game Data list scrolls with the mouse wheel. The Library remains locked
   while the editor is open.

## Upgrading and conflict policy

The v5.1.0 delivery uses the Windows installer (`Setup.zip` contains the same
`Setup.exe` that is also offered separately). The old portable
`O2EM-NG-Beta-5-v5.1.0.zip` is not published and is not the delivery format.

The installer uses the established application identity and user install
location. Upgrading preserves:

- the user game database and custom metadata;
- My Real Collection records;
- favorites, personal ratings and play history;
- settings, ROMs, BIOS files, personal media and save data.

The installer updates program files, documentation, licence texts and
`Docs\O2EM-NG_User_Manual.pdf`. For `BOXART`, `MANUALS`, `SCREENSHOTS` and
`Voice`, it adds missing bundled files but does **not** overwrite an existing
file with the same name, so user-supplied or user-modified media is preserved;
user additions with other names are preserved. Keep a backup of personal data
before any major upgrade.

`GAMEDATA\mycollection.db` and its copies, backups, exports and SQLite sidecars
are private user data and are never included in the package. A new installation
receives the supplied catalogue seed; an existing database is preserved and
migrated with automatic backups in `GAMEDATA\Backups`.

## Check for updates

Settings > **CHECK UPDATES** asks the GitHub API for the newest publicly
published O2EM-NG release and compares it with the installed version (v5.1.0).
Draft releases are not returned by that API. If a newer public release exists,
**VIEW RELEASE** opens the GitHub release page in the default browser. Nothing
is downloaded or installed automatically. While v5.1.0 remains a draft, public
update checks continue to report the current published release, v5.0.2.

## Beta 5 highlights

- New NG emulation core and MCS48 CPU.
- Unified machine scheduler and timebase.
- New i8244/i8245 VDC and G7000/Odyssey² convergence.
- G7400/Videopac+ EF9340/EF9341/VPP support.
- New NG audio device and WAV-based The Voice.
- C7010 chess as NG special hardware.
- Existing frontend, library, database and controller workflows preserved.
- Compatibility and regression improvements across standard and Plus titles.

## Window and My Real Collection

The main window uses a Windows 95-style title bar (with minimize, maximize/restore
and close) and a File / Library / Settings / Tools / Help menu bar. The menu bar
is a visual shell; use the tabs, panels, About-page buttons and Settings. You can
drag the title bar to move the window, double-click it to maximize or restore,
and drag the window edges to resize.

**My Real Collection** is a separate page for your own physical Videopac games.
It uses its own database, kept apart from the main game catalogue, which stays
read-only. From this page you can:

- Add, edit and remove entries.
- Mark a title as **Wanted**.
- Search and sort, and track quantity and duplicates.
- Record separate **cartridge, box and manual** conditions.
- Link an entry to a library game so its title, number and box art are reused.
- Export the list as a CSV file.

Nothing from My Real Collection is written into the main catalogue, and no cover
or metadata is copied into it.

## C7010 Chess setup

C7010 support is complete and accepted by the project owner. Chess needs both
the cartridge ROM and the separate **8 KiB C7010 processor firmware**, in
addition to the selected console BIOS:

```text
BIOS/
  G7000.bin                 (or your selected console BIOS)
  C7010/
    c7010_z80.bin
ROMS/
  vp_C7010.bin
```

Check the C7010 firmware status in Settings, then launch the chess cartridge.
The firmware is not a replacement for the G7000/G7400 BIOS.

### Start a game

1. At **SELECT GAME**, press **1**.
2. Press **Y / YES** to play white and move first, or **N / NO** to play black.
3. Choose the playing level.
4. Enter a move such as **E2-E4**, then press **Enter**. Wait for the computer reply.

For a quick test, use **1 -> Y -> 2**. According to the original manual, level
**2** is a beginner level with an approximate ten-second response time on the
original hardware. Emulator thinking times may differ. **Level 1 is tournament
mode, not the easiest level.** The manual describes a total thinking-time budget
of about one hour for 30 computer moves.

When you choose white, your pieces appear at the bottom, with **A-H** from left
to right and rank **1** at the bottom. Choosing black reverses the board
orientation. Keyboard **Y / YES** is a chess choice; **Xbox Y** is the
controller-port shortcut. NSC800 timing remains approximate.

## Controls

### Frontend

- Enter / controller A: select.
- Esc / controller B: back.
- About page: click **Official GitHub project** or **Open O2EM-NG User Manual**.

### In game

- F5 / controller B (East): reset.
- Esc / controller Back/View: return to the game library.
- Xbox Y (North): swap controller ports.
- Use the keyboard for chess setup and move entry.

## Please test (v5.1.0 beta testing)

- The Voice: samples loaded/not loaded, Enabled on/off, each volume step and a
  supported title.
- Per-game Region Override: Global/PAL/NTSC launches, global setting unchanged,
  G7400 NTSC request behaviour, and RESET COMPAT./EXPORT COMPAT.
- ROM Edition and G7000/G7400/Videopac+ compatibility fields and BIOS guidance.
- Media matching: select games with multiple media, no media, plus/plain
  variants and games whose ROM is absent; confirm each shows only its own
  screenshots/videos, counters match, unlinked files are ignored, and the
  official catalogue/red numbers remain visible when `ROMS` is empty. Check the
  revised manual explanation and Figure 3A on pages 12-13.
- About > Open O2EM-NG User Manual: normal opening and the missing-PDF error.
  The button and updated manual PDF were reviewed and approved by the project
  owner; the prepared release includes the same manual path and a separate
  manual PDF download.
- Game Data mouse-wheel scrolling and saving only changed fields.
- Media completeness: matching/counters are fixed, but not every media file is
  claimed individually verified; further investigation of potentially missing
  screenshots is closed by owner decision. Report any clearly wrong game/media
  association or counter.
- Installer upgrade preserving user media and adding missing bundled files.
- Settings > CHECK UPDATES and VIEW RELEASE (browser-only; no automatic
  download or installation).
- Standard G7000 titles, G7400/Videopac+ titles, C7010 regression games,
  keyboard/controller coexistence, reset/return/port swap and PAL/NTSC
  configurations where applicable.

Report any game, BIOS, region, controller and exact reproduction steps that
differ from expected behavior.

## Reporting a problem

Include the version, Windows version, selected console/BIOS and region, game
name, startup choices (for example **1 -> Y -> 1**), exact move sequence,
expected result, and actual result. Attach a screenshot or a short video for
visual issues. Mention whether reset or return to the library worked. Do not
upload BIOS or game ROM files.

## Legal and release status

O2EM-NG does not include console BIOS files, C7010/C7420 firmware or game ROMs;
supply your own legally obtained files. The v5.1.0 package rules include
`BoxArt/`, `Manuals/`, `SCREENSHOTS/` and `Voice/`; their redistribution-rights
basis is inventoried in `Docs/Media_Distribution_Inventory.md` and must be
confirmed before public release. Game titles, artwork, manuals, gameplay
visuals and voice samples remain subject to their respective rights holders.
Package inclusion does not make media Git-tracked. The private
`GAMEDATA/mycollection.db` and related copies/sidecars are never distributed.

O2EM-NG is a mixed-licence project. See `Docs/COPYRIGHTS.txt`,
`Docs/CREDITS.md`, `Docs/SOURCE_PROVENANCE.md`, `Docs/THIRD_PARTY_NOTICES.md` and
`Docs/Licenses/`.

v5.1.0 is a prepared GitHub release draft, not published, and has no
publication date. The published release remains v5.0.2. Publication follows
only after the remaining release gates (isolated production-installer run and
documented media/Voice redistribution basis) are satisfied; the website is
handled separately.
