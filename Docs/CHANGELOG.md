# Changelog

## 5.1.0 "Beta 5" - published 22 December 2026

v5.1.0 was published on 22 December 2026 as O2EM-NG Beta 5 v5.1.0 - The Voice
Christmas Update (GitHub prerelease under tag `v5.1.0`). It builds on the frozen
NG core and adds the following verified work since v5.0.2. Documented
limitations remain on record: the final production Setup.exe was not run in a
fully isolated Windows environment/profile, and no per-file media/Voice
redistribution basis is documented; publication followed the project owner's
decision to proceed and is not a claim of verified rights clearance.

### The Voice and audio

- Added the WAV-based The Voice device: WAV samples in the `Voice` folder are
  loaded and mixed with game audio through the NG audio path.
- Settings adds the THE VOICE group with an Enabled checkbox, Voice Volume
  (0, 20, 40, 60, 80 or 100 percent) and a loaded-sample status. The Voice
  badge/status is also shown in the Library/Game Data voice fields.
- The existing WAV-based The Voice is included; its raspy synthesized
  character is accepted and is not a release blocker. Native Voice is separate
  and is not integrated.

### Metadata, region and compatibility

- Added per-game Region Override (Global / PAL / NTSC) for individual launches.
  It never changes the saved global Region Mode. The G7400 profile remains PAL,
  and an NTSC request is shown as a request.
- Added ROM Edition metadata: Other / Unknown, Videopac - Europe,
  Odyssey² - USA and Odyssey - Brazil.
- Added G7000/G7400/Videopac+ compatibility metadata, Library compatibility
  boxes and BIOS guidance/preferred BIOS hints.
- Extended Game Data with the fixed GAME IDENTITY block (Database ID, Videopac
  No., ROM File, resolved Box Art File and full path) and grouped GAME
  INFORMATION / COMPATIBILITY / ADDITIONAL INFORMATION fields.
- Game Data scrolls with the mouse wheel; RESET COMPAT. clears compatibility
  and Videopac+ overrides and returns the per-game region to Global (leaving
  The Voice Supported and ROM Edition unchanged).
- EXPORT COMPAT. writes saved console-compatibility overrides to
  `GAMEDATA/console_overrides.csv`.
- Fixed screenshot/video matching. Every game now resolves only media matching
  its stable catalogue/filename identity (`MediaKeyFor`-equivalent priority,
  with `vp_`-prefix alias compatibility), whether or not its ROM is installed.
  The old empty-ROM `folder / ""` fallback that collected the entire
  `SCREENSHOTS` folder (and loose prefix matches such as 01 vs 01+/10/11+ and
  60 vs 60+) is removed; unlinked files are ignored, duplicate paths are
  unique, multiple legitimate images for one game are preserved, and counters
  and totals follow the matched lists. The official catalogue remains visible
  with an empty `ROMS` folder; red numbers mark games whose ROM is not
  installed.
- The genre fallback no longer copies the platform or ROM category. Cover
  coverage expanded with explicit regional aliases and verified year/publisher
  corrections. Saving the editor updates only changed fields.

### Application manual and documentation

- Added the About-page **Open O2EM-NG User Manual** button. It resolves
  `Docs/O2EM-NG_User_Manual.pdf` relative to `O2EM-NG.exe` (independent of the
  current working directory), opens it in the Windows default PDF viewer with
  no internet requirement, and shows a clear expected-path message if the file
  is missing or cannot be opened. The selected-game Manual tab is unchanged.
- Verified the manual button in an isolated Debug x64 build in a separate work
  and output directory: the button is visible and clickable on About; it opens
  the executable-relative runtime PDF from another working directory; a missing
  PDF shows the expected-path warning without a crash; and the selected game's
  Manual tab is pixel-identical after returning from About and still opens its
  own game manual. The owner-approved manual PDF was not modified by the button
  work. The `ShellExecuteW` failure branch is handled by a separate error dialog
  (statically reviewed). The button and manual PDF were owner-accepted; the
  local Release/ZIP/installer candidates include the same relative manual path.
- Updated `Docs/manual/content.txt` and regenerated the user manual PDF/DOCX for
  v5.1.0, preserving the existing owner-supplied manual images. The Chapter 4
  explanation now states that the official catalogue is shown with an empty
  `ROMS` folder and that red numbers mark games whose ROM is not installed, and
  adds a cropped owner-supplied catalogue-list illustration (Figure 3A) without
  the obsolete incorrect media counters. The original screenshot is preserved
  unmodified; the manual grew from 36 to 37 pages (contents pages 2-3 and body
  pages 12-13 changed; later pages were renumbered). The updated manual PDF and
  manual button were reviewed and approved by the project owner.
- Corrected the manual for the final delivery: Chapter 3 (pages 8 and 10), the
  application-manual/media section (page 21), media troubleshooting (page 31),
  reporting (page 32) and Appendix C (page 37) now describe `Setup.zip` as
  containing the installer, the separate Setup.exe and manual PDF downloads,
  and the published status/date. The corrected PDF (37 pages, SHA-256
  `4A1B598B285FADC903BA5F39960DFB2E03A70B113A38CDCE830023E1940D677B`) is
  identical inside the installer and as the separate release attachment.
- Updated README, Docs/readme, Project notes, Release packaging, provenance,
  third-party notices, licensing index and Roadmap/Release Notes system pages
  for v5.1.0 and its published release delivery.
- Added v5.1.0 Release Notes and Quick Start guide (published 22 December
  2026).
- Documented the published v5.1.0 GitHub release delivery: `Setup.zip` contains
  the installer, the same Setup.exe is offered separately, the corrected manual
  PDF is available separately and is installed at `Docs\O2EM-NG_User_Manual.pdf`,
  and the old portable ZIP is not the published delivery. Documented Settings >
  CHECK UPDATES as a check of the newest publicly published GitHub release
  (drafts excluded) that only offers VIEW RELEASE and never downloads or
  installs automatically; the published v5.1.0 release is returned by that
  endpoint.
- Added the owner-supplied, AI-generated Christmas release poster unchanged at
  `Docs/images/o2em-ng-v5.1.0-christmas-poster.png` with origin/scope notes in
  `Docs/images/README.md` and the media inventory; it does not replace credits
  or rights records. The poster is shown at the top of the published GitHub
  release description and public README; the release description includes the
  greeting "Merry Christmas from all of us at O2EM-NG!".

### Packaging and media preparation

- Updated `tools/release-manifest.json` and packaging rules for v5.1.0:
  `BoxArt/`, `Manuals/`, `SCREENSHOTS/` and `Voice/` are content folders; the
  approved application manual PDF is shipped at the same
  `Docs/O2EM-NG_User_Manual.pdf` path used by the app, ZIP and installer;
  required licence texts are carried locally under `Docs/Licenses/`.
- Updated the manifest seed hash to the verified current
  `Gamedata/o2em-ng.db` SHA-256
  `05C6C4DFE9CB2129B7ECCEAE7A0632DBF24603B6AA540B767AAF4A96CE6B0529`. No
  database contents or schema were changed; copies populate
  `GAMEDATA/o2em-ng.db` and `GAMEDATA/catalogue.db`.
- Earlier Debug x64, Release x64 plus portable ZIP and Windows x64 installer
  candidates were built and locally tested in separate work/output directories.
  Local checks covered clean installation and portable start, manual opening in
  installed and portable copies, bundled media/Voice paths, privacy exclusions,
  upgrade preservation of user data/private collection/media, and the installer
  media conflict policy. Existing `x64\Debug`, `x64\Release`, `dist` and
  `Installer\Output` were preserved. The earlier ZIP/installer candidates
  predate the media matching correction and are preserved for comparison only,
  not publication.
- Rebuilt Debug x64 and Release x64 after the media matching correction in
  `D:\Project\O2EM-NG-ReleaseWork\v5.1.0-mediafix\`; verified both
  configurations on copied data without ROMs (64-game official catalogue with
  red numbers, 24 zero-media games, 49 matched media items) and with copied
  ROMs (125 games, 76 matched media items, max 6 for one game), including
  unlinked files, a game subfolder, multiple legitimate images and prefix
  collision cases 01/01+/10/11/11+/43/43+/60/60+. BoxArt and manual resolution
  remained identical to the working Debug reference (122 covers, 84 manuals of
  125 ROM games). The owner has stopped further investigation of potentially
  missing screenshots; the media inventory is not claimed to be complete or
  individually verified for every file.
- Generated final local release candidates from the corrected source and the
  owner-approved manual under
  `D:\Project\O2EM-NG-ReleaseWork\v5.1.0-final\`: complete Release package
  folder, portable ZIP, Windows x64 installer, separate manual PDF and SHA-256
  lists. Verified package/ZIP contents and checksums, seed hash, privacy
  exclusions, owner-approved manual hash, clean extraction/start, copied
  media/BoxArt/Game Data, Voice sample loading and manual button path. Because
  Windows Sandbox/isolated profile was unavailable on the host and the host has
  an ordinary v5.0.2 installation, the production installer was not executed
  to avoid changing the ordinary host installation, shortcuts or registration;
  its payload/archive was inspected and the same Inno Setup rules were tested
  with a unique-AppId, unique-shortcut test-harness build on copied older test
  data, preserving user DB/collection/settings/media and not overwriting
  same-named files. The ordinary host installation/registration and original
  project outputs were verified unchanged.
- Rebuilt the final release package in separate work/output directories with the
  corrected manual: `O2EM-NG-Beta-5-v5.1.0-Setup.zip` contains one
  `O2EM-NG-Beta-5-v5.1.0-Setup.exe` verified byte-identical to the separate
  Setup.exe; the separate `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` is
  byte-identical to the manual inside the installer; and
  `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` carries current checksums. The old
  portable `O2EM-NG-Beta-5-v5.1.0.zip` was not published. The release was
  published 22 December 2026 as a GitHub prerelease under tag `v5.1.0`; the
  earlier build/tag commit `203c182` was not moved, and publication/documentation
  changes are documented separately from the binaries' build commit.
- Added `.gitignore` rules to keep raw media folders (`BoxArt` media, `Voice`,
  `SCREENSHOTS`, `Extras`, module firmware folders), build artifacts (`$out`),
  internal audit/report folders and generated manual DOCX outside public source
  tracking without deleting local copies. Added the new Voice and compatibility
  sources, manual sources/PDF, licence texts and release poster explicitly.
- Documented limitations remain on record: the final production Setup.exe has
  not been run in a fully isolated Windows environment/profile, and no per-file
  or per-folder media/Voice redistribution basis is documented; publication
  followed the owner's decision and is not a claim of verified rights clearance.
- Added `Docs/Media_Distribution_Inventory.md` recording the media/Voice
  inventory and the missing redistribution-rights basis. Publication of v5.1.0
  followed the project owner's decision to proceed and is not a claim of
  verified rights clearance.
- Documented the installer conflict policy: existing user media is preserved
  by the installer while missing bundled files are added; the old portable ZIP
  is not the published delivery. `mycollection.db` and all
  copies/backups/exports/SQLite sidecars remain private and excluded.
- C7010 support is complete and accepted by the project owner; no open C7010
  work is part of v5.1.0.

### Known limitations

- Puzzle Piece Panic! does not draw its playfield objects; cause not
  established (stage 3Q), work deferred, no fix scheduled for v5.1.0.
- Flash Point remains the single G7000 pixel-perfect comparison difference.
- Videopac+ static-character orientation follows the readable legacy/BIOS
  convention; MAME renders the same static charset mirrored.
- G7400 is PAL-only in the hardware profile.
- Audio is improved but not subjectively perfect; The Voice's raspy character
  is accepted. Native Voice is separate and not integrated.
- C7420 firmware is detected only; emulation is not included.
- Edit Game Data caret/text-selection polish remains minor deferred work.
- Current `Gamedata/o2em-ng.db` was verified and used as the manifest seed
  without changing its contents or schema; `mycollection.db` remains private
  and excluded.

## 5.0.2 "Beta 5" - Licensing and attribution update

This is a licensing, copyright, attribution and source-provenance update. The
NG emulation engines, C7010 support, audio, video, timing, input, databases and
collections are unchanged.

### Copyright and notices

- Restored the exact original O2EM copyright notice in `Docs/COPYRIGHTS.txt`
  alongside the unchanged Clarified Artistic License text.
- Added prominent Clarified Artistic License section 3 modification notices to
  the modified O2EM-derived source files.
- Added the complete MAME BSD 3-Clause notice, copyright holders and disclaimer
  in `Docs/Licenses/LICENSE.MAME-BSD-3-Clause.txt`.
- Added MAME provenance headers to the adapted VDC/VPP source files and to the
  embedded i8244 character ROM.
- Added the O2EM provenance header to the embedded EF9340 character table.
- Corrected inaccurate "independent implementation / no verbatim source copy"
  claims for the adapted VDC/VPP portions.

### Third-party notices

- Added `Docs/Licenses/LICENSE.SDL3_ttf.txt`.
- Added `Docs/Licenses/LICENSE.Microsoft-VCRuntime.txt`.
- Added `Docs/THIRD_PARTY_NOTICES.md` with the component mapping.
- Verified SDL3, SDL3_image, PDFium and the Microsoft runtime notices in the
  distributed package.

### Provenance and credits

- Added `Docs/SOURCE_PROVENANCE.md` as the permanent component-level register.
- Added `Docs/CREDITS.md` as the canonical credits source.
- Added a root `LICENSE` component-licensing index and a root `README.md`.
- Documented the dual O2EM/MAME provenance of the 512-byte i8244 character ROM
  (identical bytes in O2EM `cset.c`, CRC32 `B46A3F31`).
- Documented the O2EM provenance of the 2,560-byte EF9340 character table.
- Recorded the remaining open questions: underlying hardware-ROM copyright,
  gameplay screenshot/video rights, and Microsoft runtime notice requirements.

### Application

- Expanded the About, Credits and Special Thanks pages.
- Release Notes now describe the v5.0.2 licensing update.
- Version is `5.0.2`; Windows numeric metadata is `5.0.2.0`.

### Packaging

- The installer and portable package now include the credits, provenance,
  third-party notices and all applicable licence texts.

## 5.0.1 "Beta 5" - UI update

This is a Windows frontend and usability update to Beta 5. The NG emulation
engines, C7010 support, audio and timing are unchanged.

### Edit Game Data

- Corrected mouse row activation; rendering and hit-testing now share the same
  row geometry.
- Game Library input is locked while Edit Game Data is open, preventing
  accidental library scrolling or changes to the selected game.

### Check Updates

- Improved GitHub JSON parsing and error handling.
- Invalid responses and network failures are no longer reported as successful
  update checks.
- The existing asynchronous WinHTTP implementation and numeric
  major/minor/patch comparison remain intact.

### About and Game Library

- Expanded the About page with project, O2EM heritage, NG architecture,
  supported hardware, preservation goals and project links.
- Recently Played automatically scrolls the Game Library to the selected game.
- Favorites automatically scrolls to the selected favorite without unnecessary
  movement when the entry is already visible.
- Added a START GAME button below DELETE in Cover / Media, using the existing
  launch function and disabled when the selected game cannot be launched.

### My Real Collection

- Renamed the user-facing My Collection feature to My Real Collection; the
  existing database schema and collection data are preserved.
- Game Details can be edited directly without opening the separate Edit Entry
  dialog. Existing persistence and validation logic is reused.

### Known minor limitation

- The mouse wheel does not scroll inside Edit Game Data. Game Library input is
  locked while the editor is open, preventing accidental changes to the
  selected game. This limitation is accepted for v5.0.1.

## 5.0.0 "Beta 5" - released

Beta 5 is the initial public Beta 5 release. It is built around the new NG
emulation core; Beta 4 / v0.31.0-beta remains the previous release.

### NG emulation core

- New MCS48-NG CPU and machine bus.
- Unified machine scheduler and timebase.
- New i8244/i8245 VDC implementation.
- G7000 / Magnavox Odyssey² convergence.
- G7400 / Videopac+ EF9340/EF9341/VPP support, including corrected static
  character orientation.
- New NG audio device.
- C7010 Chess supported as NG special hardware, with the existing NSC800 module
  attached to the NG machine.

### Preserved user workflow

- Existing frontend, library, database, settings, import and controller
  workflows remain in place.
- Beta 5 uses the NG machine as the release-candidate engine in both Debug
  and Release. `O2EM_CORE=legacy` remains an explicit A/B override.
- Personal 0-5 star rating for each permanent catalogue entry, shown in the
  Library Game Information panel. Click a star to set the rating (1-5); click
  the currently selected final star again to clear it to "Not rated" (0). The
  rating is stored per game and works whether or not the ROM is installed.
- The legacy free-text "Rating" metadata is preserved unchanged in the
  database for backward compatibility, but is no longer shown in Edit Game
  Data; the new personal rating replaces it in Game Information. Existing
  legacy rating values (for example a stored "Not good") are not modified.

### Compatibility and regression

- Standard G7000, G7400/Videopac+ and C7010 regression suites added and
  expanded.
- NG-4 G7000 matrix: 142/143 pixel-perfect; Flash Point remains the single
  G7000-only difference.
- NG-5 G7400 matrix: 24/25 GREEN, 1 YELLOW.
- Input integration, audio conformance and host-command coverage added.

## 0.31.0-beta "Beta 4" - Released

Beta 4 is the previous published release. The most recent work is listed first.

### Win95 window chrome and framed banner

- The SDL window is now borderless and presented as a classic Windows 95
  window. The frontend draws a custom client-side title bar (application icon,
  white title text, minimize / maximize / close buttons) and a gray menu bar
  with File, Library, Settings, Tools and Help. The menu bar is a visual shell;
  its entries are not wired to actions yet.
- Normal window behavior is preserved on the borderless window: dragging the
  title bar moves the window, double-clicking it toggles maximize/restore, the
  three title-bar buttons minimize / maximize / close, and the window edges
  resize it. Fullscreen continues to work. There is no duplicate native title
  bar.
- The layout now reserves a 26 px title bar and a 22 px menu bar (48 px total).
  The existing `assets/O2EM-NG_Header.png` artwork is unchanged; it is now
  framed inside the UI with a 6 px gray margin at 110 px high instead of
  spanning edge to edge. The navigation row and content area moved down to
  match. See `frontend_chrome.h/.cpp`, `frontend_layout.cpp`, `frontend_tabs.cpp`
  and `frontend_panels.cpp`.

### My Collection - personal physical collection

- New dedicated page for the user's own physical Videopac collection, backed by
  its own database `GAMEDATA/mycollection.db`. It is logically separate from the
  main preservation database; the main DB is read only and never receives
  collection data.
- Add Entry, Edit Entry, Remove (with confirmation), Mark Wanted / Unmark Wanted,
  search, sortable columns, quantity and duplicate handling, collection
  statistics, and UTF-8 CSV export.
- Wanted state is visible as a dedicated "Wanted" column in the main table and
  as a compact "W" status box in the Library summary panel.
- Reference linking resolves a collection entry back to a main-library game so
  the existing title, catalogue number and box art are reused read-only. No
  cover art or metadata is copied into the collection database.
- Cartridge, box and manual condition are tracked separately with a shared
  controlled vocabulary (Mint, Near Mint, Excellent, Very Good, Good, Fair,
  Poor, Damaged, plus blank). A component that is not present stores no
  condition.
- The Notes field is a real multiline editor: one-line-height caret, UTF-8 safe
  Backspace/Delete, arrow and line navigation, Enter for new lines, scrolling,
  and mouse caret placement. Every editable field supports Ctrl+A/C/X/V with
  UTF-8 clipboard handling.
- The Library dashboard gained a compact "My Collection" summary panel with
  # / Title / Cart / Box / Manual / W columns and Owned / Boxed / Manuals totals.

### UTF-8 SDL media paths

- Media loading now converts `std::filesystem::path` values to UTF-8 before
  passing them to SDL. Previously `path::string()` produced an ANSI string while
  the SDL image APIs expect UTF-8, so files whose names contained non-ASCII
  characters (for example U+2014 EM DASH) failed to load. The change is narrow
  and SDL-facing (`frontend_boxart.cpp`, `src/frontend/frontend_screenshot.cpp`);
  it is not a migration of the database, library or path architecture to UTF-8.

### Earlier Beta 4 work


- Self-updater Phase 1 centralized the application version: src/version.h is
  now the single authoritative definition, feeding the Windows VERSIONINFO
  resource (numeric 0.31.0.0), the About page and the Settings "Current
  version: v0.31.0-beta" line. The product version string is 0.31.0-beta.

- Self-updater Phase 2 added a manual update check to the Settings screen:
  the CHECK UPDATES button queries the GitHub releases API on a background
  worker thread and the status line reports Checking..., Up to date, a new
  available version, or Could not check for updates, without blocking the
  UI. VIEW RELEASE opens the public GitHub release page in the browser;
  nothing is downloaded, extracted or installed.

- Phase 2 reliability fixes (human QA approved): a repeat CHECK UPDATES
  press no longer terminates the process - a completed-but-still-joinable
  worker is moved under the update mutex and joined outside it before a new
  one starts, and a running worker is never joined. Release tags are now
  parsed strictly (optional v, required MAJOR.MINOR.PATCH, optional
  -suffix or +suffix), so malformed tags report "Unexpected GitHub version
  format" and "Could not check for updates" instead of silently comparing
  as 0.0.0. Repeated checks verified with no crash, abort, deadlock or
  freeze; Phase 3 (automatic checks or downloads) has not started.

- Two new Win95 panels use the unused Library space right of Emulator
  Settings. Library Folders lists the runtime ROMs, Box Art, Screenshots /
  Media, Manuals and BIOS / Firmware folders with an OPEN button per row that
  opens that folder in Windows Explorer (paths reuse the existing runtime
  folder conventions and nothing is created). Collection Statistics counts
  the current library only - Games, Favorites, Box Art, Screenshots, Videos
  and Manuals - with no completeness, percentage or official-total figures.
  When the column is narrow the panels switch to a compact fallback with
  short labels and hide the footer note, and they fold away entirely when the
  layout has no room for them.

- Library Cover / Media is now the main media viewer: the standalone Screenshot
  tab was removed and its full viewer (still images, GIF animation, silent
  looping MP4 through Windows Media Foundation, Previous/Next browsing with
  counter) is reached through Box Art / Screenshots buttons under the cover.
  Mode switches and game changes stop playback cleanly. A per-item DELETE
  button removes only the currently displayed cover or screenshot, with
  confirmation, to the Recycle Bin. Import Center deletion still removes whole
  categories and is unchanged.

- Game Library became a full-height classic list: alternating rows fill the
  panel and a Win95 scrollbar (wheel, arrows, track, draggable thumb) appears
  when the collection exceeds the visible rows. Keyboard/PageUp/PageDown
  selection keeps the selected game visible. Favorites scrolls the same way and
  the "+ N more" fallback is gone.

- Win95 push buttons with pressed states replace text-styled actions: Library
  Quick Add imports (the cover action is now labelled "Import Cover..."), EDIT
  GAME DATA / SAVE / CANCEL, and a new DELETE GAME DATA. The O2EM-NG panel
  tagline now reads "The Videopac Experience".

- DELETE GAME DATA removes only the selected database/catalogue entry after an
  explicit confirmation that names the entry. ROM files, covers, screenshots,
  GIF/MP4 media, manuals, BIOS and firmware are never touched. Deleted
  catalogue entries are remembered in a suppressed_catalog_entries table so the
  permanent catalogue does not reseed them; importing the ROM again creates a
  fresh entry.

- Emulator Settings in the Library gained a Fullscreen checkbox below
  Scanlines, sharing the existing persisted fullscreen setting with the
  Settings screen; BIOS and REGION dropdowns were shortened. System Information
  now reports C7010 and C7420 NSC800 firmware status using the same detection
  as Settings.

- Catalogue identity fix: Videopac+ cartridges are separate identities (54 is
  not 54+). Historical Plus filename spellings (vp_NN+, vp_NNpl, vp_NN_12,
  vp_NN_12fix, vp_NN_16) now resolve to the same N+ catalogue entry, removing
  duplicate plain-number rows while N and N+ remain fully independent.

- ROM presence is now decided by the actual ROM directory: ALL GAMES lists the
  full permanent catalogue, and the Videopac number shows green when the exact
  ROM is installed, red when the catalogue entry has no ROM, and stays blank
  for games without a catalogue number; the Game Information number plate
  behaves the same. Missing-ROM entries stay selectable for metadata and media
  and refuse to launch with guidance; importing the ROM reactivates the
  existing entry without duplicates.

- Library makeup: number/title/favorite columns, alternating rows, vector gold
  favorite stars and row-aligned mouse selection. Full catalogue names are
  retained; long titles are shortened only for display. Narrower portrait cover
  frame and compact catalogue number field.

- Win95 UI stage 2: classic captioned group frames in Library, grey
  information/settings/favorites panels, aligned blue metadata labels and a
  distinct Videopac number field. Media and description retain white
  backgrounds. Dashboard action coordinates and emulator behavior are
  unchanged.

- Win95 UI stage 1: larger 1600x960 startup window bounded by the desktop, a
  desktop-aware minimum size, grey workspace, navy selection/headings, narrower
  library and more room for cover/information. Existing tabs and actions
  remain. Search and thumbnail gallery are planned for a later stage.

- Screenshot import and previews support MP4 videos: silent playback loops
  while visible, using Windows Media Foundation on a decoding thread. Switching
  games or tabs releases playback. Still images and animated GIFs remain
  supported.

- Screenshot view plays animated GIF previews using frame delays, looping while
  visible. Switching away releases the animation; returning restarts it. GIF
  files can be imported and discovered alongside still screenshots.

- VP31 Musician and VP40 4 in 1 Row now activate XROM mapping by CRC: fixed
  3 KiB program mapping and bounded MOVX access to the full 4 KiB cartridge.
  Includes the French VP40 variant. Gameplay verification pending.

### Initial Beta 4 preparation (13 September 2026; baseline 0030AD)

Prepared 13 September 2026; development baseline 0030AD, retaining 0030AC fixes.

### Added

- Embedded application/window icon based on the O2EM-NG emblem.
- Automatic Release folder/ZIP with SDL, PDFium, C++ runtime DLLs and game catalogue.
- Beta 4 installer sourced from that package; existing user databases are preserved.

- C7010 Chess module support with separate NSC800/Z80-compatible execution,
  8 KiB firmware, 2 KiB RAM, communication latches and interleaved CPU execution.
- Separate C7010 firmware status in Settings; firmware is supplied by the user.
- A Beta 4 quick start guide with chess setup and community testing instructions.

### Fixed

- Per-user installation allows imports and settings saves without administrator rights.
- Import source folders are remembered separately from automatic destination folders.
- Distribution includes the populated 222-record catalogue, with personal
  favorites and play history reset.

- Cartridge write routing that interfered with C7010/VDC communication.
- Lost enabled timer interrupts when the 8048 was already servicing an interrupt.
- NSC800 relative-jump target calculation that produced wrong board coordinates,
  including E2-E4 visually emptying G2.
- C7010 lower-board clipping and flickering characters during row updates.

### Changed

- Detailed C7010 diagnostics default to off in Debug and Release; important error
  messages remain. `O2EM_C7010_TRACE=1` enables developer tracing when rebuilding.

### Validation and limitations

- Several moves and computer replies tested locally; pieces remained visible and
  0030AC was reported free of flicker, with appearance compared to real hardware.
- All 128 firmware coordinate conversions passed, including with optimization.
- 0030AD Release x64 built without errors or warnings. Final Release gameplay,
  packaged/clean-PC testing and a fresh ordinary-game regression pass remain pending.
- Full games and special chess moves are not yet verified. Final testing on both
  G7000 and G7400 is requested; thinking-time accuracy is still under investigation.
- An isolated 0030AB application hang was reported; a later rebuilt test ran.
- Local package/installer preparation is included; no GitHub release has been published.

---


## 0.30.0-beta "Beta 3"

### Added

- Integrated Game Library.
- Integrated Import Center.
- SQLite-backed game database stored in `GAMEDATA/o2em-ng.db`.
- BIOS management.
- ROM import through the frontend.
- Cover-art import.
- PDF manual import.
- Screenshot import.
- Game Information display.
- Favorites support.
- Manual opening from Game Information.
- Live media refresh after imported media is added.
- Mouse support in the frontend.

### Improved

- The frontend has developed from the original ROM browser into a more complete
  library-based interface.
- Games and related media can be added from inside O2EM-NG instead of being
  managed only through File Explorer.
- Game records and media are organized through the integrated database and project folder structure.
- Box art and game information are available directly from the library.
- Existing SDL3 video, audio, input, controller, region, and emulator-core
  behavior remains preserved.
- Controller and mouse operation in the frontend have been improved.
- The Windows 95 / Philips-era visual direction has been retained for the frontend.

### Testing

- SQLite database creation and WAL mode confirmed working.
- Game Library and launcher flow tested successfully.
- Import Center flow tested with the project data folders.
- Favorites and mouse control tested successfully.
- Game Information and manual-opening workflow integrated.
- Existing emulator behavior retained after the frontend and database additions.
- Windows x64 release package tested outside the development folder.
- Release package tested on a clean Windows PC before publication.

### Release

- Version updated to `v0.30.0-beta`.
- Beta 3 Windows x64 distribution prepared for GitHub and community testing.
- BIOS files, commercial ROMs, copyrighted box artwork, screenshots, and
  commercial manuals remain excluded from the release.
- Existing project documentation and release history are preserved and continued for Beta 3.

### Notes

Beta 3 is the largest frontend expansion since the first public Beta.

The emulator core remains based on the original O2EM work, while the
surrounding Windows and SDL3 platform now provides an integrated library,
database, import workflow, media handling, and game-information system.

---


## 0.22.1-beta "Living Room Beta Update 1"

### Added

- In-game controller port switching.
- Xbox Y now switches physical gamepad routing between the two emulated
  G7000 / Odyssey² joystick ports.
- Brief on-screen controller routing notifications:
  - `CONTROLLER PORTS SWAPPED`
  - `CONTROLLER PORTS NORMAL`
- Controller routing notification is displayed briefly in the lower-left area of the game display.

### Improved

- Single-player games that use different original joystick ports can now be
  played with one physical controller.
- Users no longer need two physical controllers simply to accommodate
  game-dependent joystick-port behavior.
- Original G7000 / Odyssey² joystick-port behavior remains preserved internally
  while the SDL3 input layer handles physical controller routing.
- Physical controller routing can be changed instantly during gameplay.
- Two-controller multiplayer remains fully supported.

### Testing

- Controller port switching tested successfully in Bowling-Basketball single-player mode.
- Two-controller multiplayer retested successfully in Gunfighter.
- Controller port switching confirmed not to interfere with normal two-player controller operation.
- Xbox Y successfully toggles between normal and swapped controller routing during gameplay.
- On-screen controller routing notification confirmed working during gameplay.

### Notes

The original Philips Videopac G7000 / Magnavox Odyssey² hardware did not have
a universal standard for which joystick port a single-player game used.

Some games expect joystick port 1 while others expect joystick port 2.

O2EM-NG continues to emulate this original behavior, but version 0.22.1-beta
adds a convenience layer in the SDL3 input system. A single physical controller
can now be switched between the two emulated joystick ports by pressing Xbox Y.

This keeps the emulated machine behavior authentic while making the emulator
easier to use with modern controllers.

---

## 0.22.0-beta "Living Room Beta"

### Added

- First public Beta release of O2EM-NG.
- Fullscreen startup mode for a more console-like experience.
- SDL3 fullscreen frontend flow.
- In-game Xbox controller shortcuts:
  - Xbox B resets the emulated machine.
  - Xbox Back/View returns from the running game to the ROM browser.
- Confirmed multiplayer controller gameplay.
- Confirmed Gunfighter two-player gameplay with real-world testing.
- Compatibility testing expanded across the current ROM set.
- Integrated Settings entry in the ROM browser.
- Controller- and keyboard-navigable Settings screen.
- Persistent `o2em-ng.cfg` configuration system.
- Saved startup display setting for fullscreen/windowed mode.
- Region mode selection:
  - Auto
  - PAL
  - NTSC
- Region-mode wiring from frontend settings into the emulator core.
- AUTO mode preserves original O2EM CRC-based compatibility behavior.
- Explicit PAL and NTSC overrides are enforced after original compatibility rules.
- Console reporting for requested region setting and active PAL/NTSC video mode.
- Community testing plan for NTSC behavior.
- Public Windows x64 Beta distribution package.

### Improved

- ROM browser now feels closer to a dedicated living-room console frontend.
- Controller flow improved for couch play.
- Returning from game to frontend is possible without keyboard use.
- Resetting games no longer requires exiting the emulator.
- Fullscreen mode better matches the intended living-room experience.
- Settings can be changed without leaving the frontend.
- Settings persist between emulator launches.
- Source layout cleaned up by removing the obsolete emulator source subfolder
  after project paths were corrected and verified.
- Release build configuration completed for Windows x64.
- Windows console/debug window removed from the Release build.

### Fixed

- In-game controller shortcut handling works through SDL gamepad events.
- Reset and return-to-browser actions are mapped correctly during emulation.
- Esc and controller B return correctly from the Settings screen to the ROM
  browser instead of exiting the frontend.
- Fullscreen OFF correctly starts O2EM-NG in a normal window instead of being
  overridden by old forced-fullscreen startup code.
- Release build SDL3 include, library, and linker configuration corrected.
- BIOS startup verified using the expected `o2rom.bin` BIOS filename.

### Compatibility

Current test status:

- Most tested games are playable with video, sound, keyboard/controller input, and frontend return.
- Gunfighter confirmed working in two-player mode.
- Atlantis confirmed working.
- Munchkin confirmed working.
- Pickaxe Pete confirmed working.
- Bowling-Basketball confirmed working.
- Cosmic Conflict confirmed working.
- Frogger confirmed working.
- Golf confirmed working.
- Spacemonster confirmed working.
- Skiing confirmed working.
- Speedway + Spin-out + Crypto-logic confirmed working.
- Stone Sling confirmed working.
- Air-Sea War & Battle confirmed working.
- Electronic Billiards confirmed working.
- Additional titles have also been tested successfully.
- AUTO, PAL, and NTSC region settings all launch successfully in current testing.
- PAL reports 50 FPS mode.
- NTSC reports 60 FPS mode.
- AUTO preserves the original O2EM compatibility selection behavior.
- External NTSC-region testing remains an important Beta priority.

### Known Issues

- Four in 1 Row currently boots to a grey screen in O2EM-NG.
- The same ROM has been confirmed working in O2EM 1.20B5.
- Investigation has shown:
  - ROM loads correctly.
  - CRC is detected correctly.
  - 4 KB / two-bank cartridge layout is detected.
  - CPU executes cartridge code.
  - External IRQ path is reached.
  - The issue may relate to special EXROM mapping behavior or another emulation-core difference.
- Four in 1 Row investigation is paused after extensive debugging and will be
  revisited through comparison with known working O2EM implementations.

### Beta Release

- Development source layout cleaned and rebuilt successfully.
- BIOS, ROMS, BOXART, MANUALS, and DOCS distribution folders are in place.
- Data folders contain explanatory README files.
- Copyright and attribution information is maintained in `DOCS/COPYRIGHTS.txt`.
- Custom `.gitignore` prevents BIOS files, ROM files, build output, and local
  development artifacts from being committed.
- Release x64 build completed.
- Release package tested outside the development folder.
- Public GitHub repository published.
- First public Beta release published.

### Notes

- Four in 1 Row has officially earned the title of first O2EM-NG nemesis ROM.
- O2EM-NG v0.22.0-beta marked the first public release of the project.
- O2EM-NG development continues through testing, compatibility investigation,
  and community feedback.