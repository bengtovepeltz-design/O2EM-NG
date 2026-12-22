# O2EM-NG Beta 5 - v5.1.0 Release Notes (GitHub release draft - not published)

**Status: prepared GitHub release draft under tag `v5.1.0` - not published. No publication date has been set.**

O2EM-NG Beta 5 v5.1.0 builds on the v5.0.2 NG core and adds the verified work
below. The published release remains v5.0.2 until v5.1.0 is published. This
document describes the prepared release draft, not a public release
announcement.

The draft remains unpublished pending (1) a run of the final production
`O2EM-NG-Beta-5-v5.1.0-Setup.exe` in a fully isolated Windows environment or
profile (the unique-AppId test harness is not a substitute) and (2)
confirmation and recording of the media/Voice redistribution basis. The
owner's decision to include files is not recorded as verified rights
documentation.

## Release delivery files

The prepared GitHub release attachments are:

- `O2EM-NG-Beta-5-v5.1.0-Setup.zip` - contains the installer
  `O2EM-NG-Beta-5-v5.1.0-Setup.exe` (verified byte-identical to the separate
  Setup.exe);
- `O2EM-NG-Beta-5-v5.1.0-Setup.exe` - the same installer offered separately;
- `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` - the owner-approved manual as a
  separate download; the same PDF is installed at
  `Docs\O2EM-NG_User_Manual.pdf`;
- `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` - checksums for those three files.

The old portable `O2EM-NG-Beta-5-v5.1.0.zip` is **not** the published delivery
and is not uploaded as a release attachment.

When published, download `O2EM-NG-Beta-5-v5.1.0-Setup.zip`, extract it and run
the contained `O2EM-NG-Beta-5-v5.1.0-Setup.exe`; alternatively download and run
`O2EM-NG-Beta-5-v5.1.0-Setup.exe` directly. The installer installs per-user
under `%LOCALAPPDATA%\Programs\O2EM-NG` without administrator rights.

## The Voice (WAV-based)

- The existing WAV-based The Voice is included. Optional speech samples are
  read from the `Voice` folder and mixed with the NG game audio.
- Settings has a **THE VOICE** group with an **Enabled** checkbox, **Voice
  Volume** (0, 20, 40, 60, 80 or 100 percent) and a status line showing how
  many samples are loaded.
- The catalogue's Voice Module field identifies titles that use speech. The
  Library shows a Voice badge/status for applicable titles.
- The WAV-based voice has a raspy synthesized character. This is accepted for
  v5.1.0 and is **not** a release blocker.
- Native Voice (synthesized speech) is a separate feature and is not integrated
  in v5.1.0.

## Per-game Region Override and ROM Edition

- **Region Override** in Game Data lets you choose Global, PAL or NTSC for an
  individual game. The choice applies to that launch and never changes the
  saved global Region Mode.
- The G7400 hardware profile remains PAL. An NTSC request on a G7400
  configuration is shown as a request and does not change G7400 timing.
- **ROM Edition** metadata supports Other / Unknown, Videopac - Europe,
  Odyssey² - USA and Odyssey - Brazil.

## Compatibility guidance and Game Data

- G7000 / G7400 / Videopac+ compatibility metadata, Library compatibility
  boxes and BIOS guidance, including a preferred-console BIOS hint.
- Game Data has a fixed **GAME IDENTITY** block with Database ID, Videopac No.,
  ROM File, resolved Box Art File and full media path.
- Remaining fields are grouped under **GAME INFORMATION**, **COMPATIBILITY**
  and **ADDITIONAL INFORMATION**, with mouse-wheel scrolling.
- **RESET COMPAT.** clears the compatibility/Videopac+ overrides and returns
  the per-game region to Global; The Voice Supported and ROM Edition are kept.
- **EXPORT COMPAT.** writes saved console-compatibility overrides to
  `GAMEDATA/console_overrides.csv`; when none exist, a message explains that.
- Fixed screenshot and video matching. Each game resolves only media belonging
  to its stable catalogue/file identity, with or without an installed ROM;
  unlinked files are ignored, duplicate paths are not repeated, multiple
  legitimate images for the same game are kept, and counters/totals follow the
  matched lists. The official catalogue remains visible when `ROMS` is empty;
  red numbers mark games whose ROM is not installed.
- The genre fallback no longer copies the platform or ROM category. Regional
  cover aliases were expanded and verified year/publisher corrections applied.
  Saving the editor updates only changed fields.
- C7010 Chess Module support is complete and accepted by the project owner; no
  open C7010 work is part of v5.1.0.

## Application user manual and documentation

- The About page adds **Open O2EM-NG User Manual**. It resolves
  `Docs/O2EM-NG_User_Manual.pdf` relative to `O2EM-NG.exe`, independent of the
  current working directory, opens the local PDF in the Windows default PDF
  viewer, and requires no internet. If the PDF is missing, a dialog shows the
  expected full path and a reinstall/place hint; if the default viewer cannot be
  launched, a separate dialog shows the path and suggests checking the PDF
  viewer association. The game Manual tab remains unchanged.
- The manual button was verified in an isolated Debug x64 build: the button is
  visible and clickable on About, opens the executable-relative PDF from another
  working directory, shows the expected-path warning when the PDF is missing
  without a crash, and leaves the selected game's Manual tab unchanged (it still
  opens its own manual). The `ShellExecuteW` failure branch is handled by a
  separate error dialog (statically reviewed). The button and approved manual
  PDF were owner-accepted; the same relative manual path is included in the
  installer and the published package content, and the manual is also offered
  as a separate release download.
- The manual was updated after those checks to explain that the official
  catalogue stays visible with an empty `ROMS` folder and that red numbers mark
  missing ROMs, and to add a cropped owner-supplied catalogue-list illustration
  (Figure 3A). The original screenshot is preserved unmodified and the obsolete
  incorrect media counters are not shown. The updated PDF and manual button
  were reviewed and approved by the project owner; other manual content and the
  owner-supplied images are preserved.
- **Approved PDF wording note:** the approved manual still contains generic
  "portable ZIP package" references in Chapter 3 (pages 8 and 10), the
  application manual/media section (page 21) and media troubleshooting (page
  31). The approved PDF is not modified; the v5.1.0 delivery is `Setup.zip`
  containing `Setup.exe` / the separate `Setup.exe`, plus the separate manual
  PDF. No separate portable ZIP is published for v5.1.0.
- README, project notes, changelog, release packaging, provenance,
  third-party notices, licensing index and the in-app Roadmap/Release Notes
  pages were updated. v5.1.0 is marked as a GitHub release draft and not
  published.

## Packaging, media and upgrade policy

- The v5.1.0 package rules include `BoxArt/`, `Manuals/`, `SCREENSHOTS/`,
  `Voice/`, the updated `Docs/O2EM-NG_User_Manual.pdf`, the current databases
  except the private `mycollection.db` and its copies/backups/exports/SQLite
  sidecars, and the required documentation, licence texts, notices and
  attribution.
- The same `Docs/O2EM-NG_User_Manual.pdf` path is used by the application and
  installer; the same owner-approved PDF is also offered as the separate
  release download `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf`.
- The installer updates program files, documentation, licence texts and the
  application manual, and adds missing bundled media files without overwriting
  existing files of the same name in `BOXART`, `MANUALS`, `SCREENSHOTS` and
  `Voice`. User additions with other names are preserved. The user game
  database and My Real Collection are preserved on upgrade.
- The old portable `O2EM-NG-Beta-5-v5.1.0.zip` is not the published delivery;
  v5.1.0 is distributed as `O2EM-NG-Beta-5-v5.1.0-Setup.zip` (containing the
  installer) and the same installer separately as
  `O2EM-NG-Beta-5-v5.1.0-Setup.exe`.
- **Media-rights release gate:** `Docs/Media_Distribution_Inventory.md`
  inventories the bundled media and Voice files and records that no per-file or
  per-folder redistribution basis is currently documented. That basis must be
  confirmed (or uncleared files excluded) before public release. Package
  inclusion is separate from Git tracking.
- Earlier local Debug x64, Release x64, portable ZIP and Windows x64 installer
  candidates were built and tested in separate work/output directories; the
  ZIP/installer candidates predate the media matching correction and are
  preserved for comparison only, not publication. Existing `x64\Debug`,
  `x64\Release`, `dist` and `Installer\Output` were preserved. The manifest seed
  hash was updated to the verified current `Gamedata/o2em-ng.db` SHA-256
  `05C6C4DFE9CB2129B7ECCEAE7A0632DBF24603B6AA540B767AAF4A96CE6B0529`; no
  database contents or schema were changed, and copies populate
  `GAMEDATA/o2em-ng.db` and `GAMEDATA/catalogue.db`.
- Corrected local Debug x64 and Release x64 test builds were verified on copied
  data with and without ROMs, including unlinked files, a game subfolder,
  multiple legitimate images per game and 01/01+/10/11/11+/43/43+/60/60+
  collision cases. BoxArt/manual resolution matched the working Debug
  reference; screenshot/video lists and counters now reflect only matched
  media.
- The final package built from the corrected source and the owner-approved
  manual PDF was produced under
  `D:\Project\O2EM-NG-ReleaseWork\v5.1.0-final\` with a separate manual PDF and
  SHA-256 lists. Package/ZIP contents, seed hash, privacy exclusions, clean
  portable/installed checks, media/catalogue view, Voice loading and
  manual-button path were verified with copied test data. The production
  installer was not run against the host's ordinary v5.0.2 installation
  because no Windows Sandbox/isolated profile was available; its payload and
  the same installation rules were verified safely with a unique-AppId test
  harness on copied older data. The owner-created
  `O2EM-NG-Beta-5-v5.1.0-Setup.zip` contains a single Setup.exe that was
  verified byte-identical to the separate `O2EM-NG-Beta-5-v5.1.0-Setup.exe`.
  The final production Setup.exe has not yet been documented as run in a fully
  isolated Windows environment; this remains a publication gate along with the
  media/Voice redistribution basis. v5.1.0 is not published.
- **CHECK UPDATES** in Settings checks the newest publicly published GitHub
  release through the GitHub API and compares it with the compiled application
  version. Draft releases are not returned by the API. When a newer public
  release exists, **VIEW RELEASE** opens its GitHub release page in the browser;
  nothing is downloaded or installed automatically. While v5.1.0 is a draft,
  public update checks continue to see v5.0.2.
- The owner-supplied, AI-generated Christmas release poster is stored unchanged
  at `Docs/images/o2em-ng-v5.1.0-christmas-poster.png` for the draft GitHub
  release presentation; its origin and scope are recorded in
  `Docs/images/README.md` and `Docs/Media_Distribution_Inventory.md`. It is not
  bundled game media and does not replace credits or the rights-basis review
  for game artwork, manuals, screenshots or Voice samples. Because the poster
  says OUT NOW, it is not displayed in the public README while the release is a
  draft.

## Installation and upgrade

The Windows installer installs for the current user under
`%LOCALAPPDATA%\Programs\O2EM-NG` and does not require administrator rights.
Existing v5.0.x installations upgrade in place. Upgrading preserves the user
game database, custom metadata, My Real Collection records, favorites, ratings,
play history, settings, ROMs, BIOS files and personal media. A new installation
receives the supplied catalogue seed. The application creates automatic
database backups under `GAMEDATA/Backups` before changing an existing database.
Keep a backup of personal data before a major upgrade. The old portable
`O2EM-NG-Beta-5-v5.1.0.zip` is not the published delivery; use the installer
from `O2EM-NG-Beta-5-v5.1.0-Setup.zip` or the separate Setup.exe.

## Known limitations

- **Puzzle Piece Panic!** does not draw its playfield objects. The cause was not
  established after stage 3Q; the work is deferred and no fix is scheduled for
  v5.1.0.
- **Flash Point** remains the single G7000 pixel-perfect comparison difference.
- Videopac+ static-character orientation follows the readable legacy/BIOS
  convention; MAME renders the same static charset mirrored.
- The G7400 hardware profile is PAL; a per-game NTSC request does not change it.
- Audio is greatly improved but not subjectively perfect. The WAV-based The
  Voice's raspy synthesized character is accepted and is not a release blocker.
- Native Voice is separate and not integrated in v5.1.0.
- C7420 firmware is detected in Settings, but C7420 emulation is not included.
- C7010 support is complete and owner-accepted; NSC800 timing remains an
  approximate instruction budget.
- Edit Game Data caret/text-selection polish remains a minor deferred item.
- Real G7400 and analog audio hardware validation remains limited.
- Screenshot/video matching is fixed, but completeness of the media inventory
  is not claimed: not every screenshot/video file has been individually
  verified. The project owner has closed further investigation of potentially
  missing screenshots; unlinked files are ignored rather than shown for
  unrelated games.

## Open questions

Recorded in `Docs/SOURCE_PROVENANCE.md` and
`Docs/Media_Distribution_Inventory.md` (not confirmed violations):

- copyright status of original hardware character data;
- redistribution-rights basis for bundled `BoxArt/`, `Manuals/`,
  `SCREENSHOTS/` and `Voice/` content and for website promotional images;
- origin, author and licence/permission for the WAV Voice samples;
- Microsoft Visual C++ redistributable notice requirements.

## Release candidate status

The release is prepared as a GitHub draft under tag `v5.1.0`, with the
attachments `O2EM-NG-Beta-5-v5.1.0-Setup.zip`,
`O2EM-NG-Beta-5-v5.1.0-Setup.exe`,
`O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` and
`O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt`. Remaining before publication:

1. Run the final production `O2EM-NG-Beta-5-v5.1.0-Setup.exe` clean/upgrade in
   a fully isolated Windows environment or profile; the unique-AppId test
   harness is not equivalent.
2. Confirm and record the media/Voice redistribution-rights basis (or exclude
   uncleared files from any public package). The owner's decision to include
   files is not recorded as verified rights documentation.
3. Address the approved PDF manual's generic "portable ZIP" wording note above
   (owner decision required; the approved PDF is not changed).
4. Publish the draft only after the gates above are met, then show the
   owner-supplied "OUT NOW" poster in the public README presentation and align
   the website in its separate phase. No release date is set and v5.1.0
   remains unpublished.

v5.1.0 is not published and has no publication date. The published release
remains v5.0.2.
