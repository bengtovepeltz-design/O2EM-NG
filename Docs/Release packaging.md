# Release packaging

> **Repository scope:** `Installer/` and `tests/` are maintained privately and
> are not published in the public repository. This document describes the
> owner's local release workflow. The public source still builds the application;
> the private installer and conformance projects remain local-only.

## v5.1.0 status

**O2EM-NG Beta 5 v5.1.0** is prepared as a GitHub release draft under tag
`v5.1.0` but is **not published** and has no publication date. Earlier local
Debug x64, Release x64, portable ZIP and Windows x64 installer candidates under
`D:\Project\O2EM-NG-ReleaseWork\v5.1.0\` predate the media matching correction
and are preserved for comparison only, not publication. Corrected Debug x64
and Release x64 builds were verified under
`D:\Project\O2EM-NG-ReleaseWork\v5.1.0-mediafix\`. New local release candidates
were generated under `D:\Project\O2EM-NG-ReleaseWork\v5.1.0-final\` from the
corrected source and the updated owner-approved manual PDF. The existing
original `x64\Debug`, `x64\Release`, `dist` and `Installer\Output` are
preserved. The manual-opening button and updated manual PDF, including the
catalogue/red-number explanation and cropped Figure 3A, were reviewed and
approved by the project owner.

### Prepared GitHub release attachments

The release candidate files for the GitHub release draft are taken from
`D:\Project\O2EM-NG-ReleaseWork\v5.1.0-final\candidates\`:

| Attachment | Contents / verification |
|---|---|
| `O2EM-NG-Beta-5-v5.1.0-Setup.zip` | Owner-created archive containing one file, `O2EM-NG-Beta-5-v5.1.0-Setup.exe`; verified byte-identical to the separate Setup.exe. 331 153 905 bytes, SHA-256 `5D1313F233D6416F0A5C71864F01B81B83174D614859B9FD2A483F3043377D6D`. |
| `O2EM-NG-Beta-5-v5.1.0-Setup.exe` | Separate installer; 331 605 101 bytes, SHA-256 `05EF2C1E677B9F83127F5A22BB1CFF8FF8A260F2754945AFF8EA386E42B607DC`. |
| `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` | Owner-approved manual; 1 985 459 bytes, SHA-256 `C9A3F3DD2E488148282299F2FADA4DD2EF7B72D3D1095E655842A697550001A1`; identical to `Docs\O2EM-NG_User_Manual.pdf` in the installer. |
| `O2EM-NG-Beta-5-v5.1.0-SHA256SUMS.txt` | Checksums for the three files above. |

The old portable `O2EM-NG-Beta-5-v5.1.0.zip` is **not** the published delivery
and is not uploaded as a release attachment. The approved PDF manual still
contains generic "portable ZIP" wording in Chapter 3 (pages 8 and 10), the
application manual/media section (page 21) and media troubleshooting (page 31);
the PDF is not modified, and the release documentation identifies `Setup.zip` /
`Setup.exe` as the actual delivery.

The release remains a draft pending (1) a run of the final production
`Setup.exe` in a fully isolated Windows environment/profile (the unique-AppId
test harness is not a substitute) and (2) confirmation and recording of the
media/Voice redistribution basis. The owner's inclusion decision is not
recorded as rights clearance. Media/Voice distribution-rights confirmation
remains a release gate below.

The owner-supplied, AI-generated Christmas release poster is stored unchanged
at `Docs\images\o2em-ng-v5.1.0-christmas-poster.png` for the draft GitHub release
presentation and documented in `Docs\images\README.md` and
`Docs\Media_Distribution_Inventory.md`; it is not bundled game media and does
not replace credits or rights records.

**CHECK UPDATES** in Settings checks the newest publicly published GitHub
release through the GitHub API (drafts are excluded) and compares it with the
compiled version. **VIEW RELEASE** opens the GitHub release page in the browser
when a newer release exists; nothing is downloaded or installed automatically.
While v5.1.0 is a draft, public update checks continue to see v5.0.2.

Build **Release | x64** in Visual Studio in the release work copy. After a
successful build, `PackageRelease` creates `dist/O2EM-NG-Beta-5-v5.1.0/` and a
matching ZIP from the validated manifest (in the release work root, not in the
original project's `dist`).

## Manifest and file selection

Edit `tools/release-manifest.json` to choose files, destinations, content
folders, empty user folders, the version number (`5.1.0`), release name
(`Beta 5`) and approved seed hash. Relative sources are relative to the project
directory; the SDL DLL sources currently remain absolute paths to this
project's SDL SDK installation. The executable comes from MSBuild's `TargetPath`
and the C++ runtime from its `VCInstallDir` redistributable folders. Missing
required files fail the packaging step rather than silently creating an
incomplete distribution.

The v5.1.0 manifest includes these package groups:

- the application executable, SDL3/SDL3_image/SDL3_ttf/PDFium DLLs and required
  Microsoft C++ runtime DLLs beside it;
- application assets (`assets/O2EM-NG_Icon.png`, header and reset sound);
- the game catalogue (`Gamedata/o2em-ng.db` and `Gamedata/Gamelist.txt`) and the
  packaged migration catalogue described below;
- `Docs/O2EM-NG_User_Manual.pdf` at the same relative path used by the
  application;
- documentation, credits, provenance, third-party notices and the complete
  `Docs/Licenses/` set required by the root `LICENSE` index, including
  `LICENSE.SDL3.txt`, `LICENSE.SDL3_image.txt`, `LICENSE.SDL3_ttf.txt`,
  `LICENSE.pdfium.txt`, `LICENSE.Microsoft-VCRuntime.txt`,
  `LICENSE.FreeType.txt`, `LICENSE.HarfBuzz.txt` and
  `LICENSE.MAME-BSD-3-Clause.txt`;
- the v5.1.0 Release Notes, Quick Start guide and media distribution inventory;
- the media content folders described below.

The licence texts are now carried locally in `Docs/Licenses/` rather than read
from the absolute SDL SDK or `third_party/pdfium` paths. The original
`third_party/pdfium/LICENSE.pdfium.txt` is unchanged.

## Media, Voice and application manual

The v5.1.0 manifest's `contentFolders` selects four required source folders
with explicit extension allowlists:

| Source folder | Package destination | Allowed content |
|---|---|---|
| `BoxArt/` | `BOXART/` | `.jpg`, `.jpeg`, `.png`, `.gif`, `.bmp`, `.webp`, `.pdf`, `.txt` |
| `Manuals/` | `MANUALS/` | `.pdf`, `.txt` |
| `SCREENSHOTS/` | `SCREENSHOTS/` | `.png`, `.jpg`, `.jpeg`, `.gif`, `.bmp`, `.webp`, `.mp4`, `.txt` |
| `Voice/` | `Voice/` | `.wav` (case-insensitive; source files use `.WAV`) |

The destination folder names match the runtime folder conventions read by
O2EM-NG relative to the executable directory (`BOXART`, `MANUALS`,
`SCREENSHOTS`, `Voice`), so the application finds bundled media without
configuration. Windows path matching is case-insensitive. Original media files
are copied unchanged; no conversion, renaming or editing is performed.

The application manual is shipped at exactly:

```text
Docs/O2EM-NG_User_Manual.pdf
```

The About-page **Open O2EM-NG User Manual** button resolves
`<executable folder>\Docs\O2EM-NG_User_Manual.pdf`, independent of the current
working directory, opens it with the Windows default PDF viewer and requires no
internet. If the PDF is missing, a dialog shows the expected full path and a
reinstall/place hint; if the default viewer cannot be launched, a separate
dialog shows the path and a PDF-association hint. The selected-game Manual tab
is separate and unchanged. This was verified in Debug and in the local installed
and portable release candidates; the owner-approved PDF at that time was not
modified by the button work. The updated manual at
`Docs/O2EM-NG_User_Manual.pdf` (SHA-256
`C9A3F3DD2E488148282299F2FADA4DD2EF7B72D3D1095E655842A697550001A1`) includes
the catalogue/red-number explanation and Figure 3A, was reviewed and approved
by the project owner, and is the manual used in the prepared release package
and the separate `O2EM-NG-Beta-5-v5.1.0-User-Manual.pdf` attachment. The same
file path is present in the package directory and the installer installation
folder. The approved manual's generic portable-ZIP wording note is recorded in
the v5.1.0 status section above; the PDF is not modified.

Media distribution rights are recorded in `Docs/Media_Distribution_Inventory.md`.
At the inventory date no per-file or per-folder rights basis is documented for
the bundled commercial artwork, manuals, captured gameplay visuals/videos or
WAV voice samples. **Do not publish a v5.1.0 package until the owner has
confirmed and recorded the redistribution basis (or removed uncleared files
from the public package).** Package inclusion does not make media Git-tracked.

## Database seed, migration catalogue and private data

The authoritative seed source is always `Gamedata/o2em-ng.db`. A Release build
also stages that exact file into both `x64/Release/GAMEDATA/o2em-ng.db` and
`x64/Release/GAMEDATA/catalogue.db` through `tools/stage-release-seed.ps1`, so
running the Release build folder directly uses the same seed and migration
catalogue as the package. Any previous runtime database in that build-output
folder is backed up as `o2em-ng.runtime-backup-<timestamp>.db` before it is
replaced.

`catalogue.db` is the system-owned Beta 5 catalogue used only for safe upgrade
merging. It is not the user's database. The current working tree has no
`Gamedata/catalogue.db`; the package script creates both
`GAMEDATA/o2em-ng.db` and `GAMEDATA/catalogue.db` from the listed seed source.

`tools/package-release.ps1` verifies the seed source, the packaged
`GAMEDATA/o2em-ng.db` and the packaged `GAMEDATA/catalogue.db` against
`seedSha256` in `release-manifest.json`. A mismatch fails the package instead of
producing a wrong release. `x64/Release/GAMEDATA` is never used as the package
source.

The verified current `Gamedata/o2em-ng.db` is the v5.1.0 seed: 278 528 bytes,
SHA-256 `05C6C4DFE9CB2129B7ECCEAE7A0632DBF24603B6AA540B767AAF4A96CE6B0529`
(also recorded in `tools/release-manifest.json`). It is used unchanged for both
packaged `GAMEDATA/o2em-ng.db` and `GAMEDATA/catalogue.db`; no older or reduced
catalogue is substituted. Static review confirmed the current schema version 5,
36-column `games` table, 254 rows and `suppressed_catalog_entries` table fit the
migration/merge queries (`MergeCatalogueSeed` selects columns present in the
current database; startup ALTER migrations add any missing newer columns to
older user databases). Migration and upgrade behaviour was exercised only on
isolated copies. The current database's contents and schema were not edited.

`mycollection.db` is private user data. The package includes the current
`Gamedata/o2em-ng.db` and migration catalogue, but **never** includes
`mycollection.db`, any copy/backup/export of it, or any SQLite sidecar.
`tools/package-release.ps1` explicitly rejects staged files matching private
collection or SQLite sidecar/backup names before the package is moved into
place. `Gamedata/Backups/`, `o2em-ng.db.backup-*`, `o2em-ng.db-shm`,
`o2em-ng.db-wal` and private collection exports such as `mycollection.csv` are
not selected.

A clean installation receives the approved seed. Upgrading an existing
installation preserves the existing user `GAMEDATA/o2em-ng.db` and
`GAMEDATA/mycollection.db`; the application startup migration merges Beta 5
catalogue additions/corrections while preserving all user-owned fields. The
migration creates safety backups under `GAMEDATA/Backups` before changing an
existing database.

## Conflict policy for existing user files

- **Installer:** program files, application documentation, licence texts and
  `Docs/O2EM-NG_User_Manual.pdf` are updated with the release. For the bundled
  media folders (`BOXART`, `MANUALS`, `SCREENSHOTS`, `Voice`), the installer
  uses `onlyifdoesntexist`: it adds missing bundled files but does not overwrite
  an existing file with the same name. User additions with other names are
  never removed. This preserves user-modified media while still giving new
  installations the bundled content. The user database seed remains
  `onlyifdoesntexist` and is never installed over an existing user database.
- **Legacy portable ZIP (not a v5.1.0 release attachment):** the old local
  `O2EM-NG-Beta-5-v5.1.0.zip` is not published as part of v5.1.0. If the plain
  portable archive is used locally, be aware that extracting it over an
  existing folder overwrites same-named files with the package copies; extract
  into a fresh folder or make a backup before merging. The v5.1.0 delivery is
  `O2EM-NG-Beta-5-v5.1.0-Setup.zip` (containing the installer) or the separate
  `O2EM-NG-Beta-5-v5.1.0-Setup.exe`.
- **Upgrades:** settings, ROMs, BIOS, the user database, My Real Collection,
  favorites, ratings, play history and personal media are preserved. Always
  keep a separate backup of personal data before a major upgrade.

## Package content and validation

Only listed files and approved content folders are included. No local
configuration, ROMs, BIOS, firmware, PDB files, build logs, `Docs/Audit/`,
`Docs/Reports/`, `Docs/cf-token.txt`, tests, installer sources or backup folders
are copied. The supplied `GAMEDATA/o2em-ng.db` catalogue is included. The
application uses the supplied catalogue and creates its own configuration.

The package must include the licensing and provenance documents:

```text
Docs/COPYRIGHTS.txt
Docs/CREDITS.md
Docs/SOURCE_PROVENANCE.md
Docs/THIRD_PARTY_NOTICES.md
Docs/Media_Distribution_Inventory.md
Docs/Licenses/LICENSE.MAME-BSD-3-Clause.txt
Docs/Licenses/LICENSE.SDL3.txt
Docs/Licenses/LICENSE.SDL3_image.txt
Docs/Licenses/LICENSE.SDL3_ttf.txt
Docs/Licenses/LICENSE.FreeType.txt
Docs/Licenses/LICENSE.HarfBuzz.txt
Docs/Licenses/LICENSE.pdfium.txt
Docs/Licenses/LICENSE.Microsoft-VCRuntime.txt
```

`tools/package-release.ps1` fails if a listed required file is missing.

Temporary frame dumps, MAME/test captures, diff images, probe output and debugger
screenshots are not part of the packaging source and are never copied from
`tests/` or local capture folders. Empty user folders (`BIOS/C7010`, `ROMS`,
`CARTRIDGES`) include README files. `BOXART`, `MANUALS` and `SCREENSHOTS`
contain their folder readme alongside the bundled media; `Voice` contains the
bundled WAV samples. Each package has `VERSION.txt` and `SHA256SUMS.txt`.

A previous package/ZIP is preserved with a `.previous-<timestamp>` suffix.
Do not use the generated distribution as your permanent playing folder.
Debug builds are unaffected. To build Release without packaging, pass
`/p:SkipReleasePackaging=true` to MSBuild.

## Installer

Run `Installer/Build Installer.bat` (or Inno Setup 7/6 `ISCC.exe` directly)
from the release work copy. The installer reads `dist/release-info.iss`,
generated from the same manifest version and release name, and consumes the
prepared package. The local v5.1.0 candidate output is
`O2EM-NG-Beta-5-v5.1.0-Setup.exe` in that work copy's `Installer\Output`.
It does not copy your development configuration. The installer uses the
established `AppId` and default user installation directory, so an existing
v5.0.x installation is upgraded in place while the user catalogue, collection,
settings, ROMs and media are preserved. The supplied database seeds new
installations; an existing user database is preserved on upgrade and uninstall.
On first Beta 5 startup, the application merges the packaged system catalogue
into the preserved user database. System/project pages (About, Credits, Special
Thanks, Roadmap, Release Notes) are compiled into the application, not read from
the legacy user `project_pages` rows. The application icon is embedded in the
executable and included for the SDL window.

The installer installs for the current user in
`%LOCALAPPDATA%\Programs\O2EM-NG` without administrator rights. The installer
display name includes the Beta 5 release identity and the v5.1.0 application
version; the installed executable carries Windows file/product version
5.1.0.0. This is required because imports, the catalogue and settings are stored
beside the executable. It does not reuse the earlier Program Files installation
directory. Existing data in an old Program Files installation is not moved or
removed automatically; copy any personal data to the new installation before
removing the old copy. Keep personal data in a writable location under your
user profile.

## Build portability constraints

These constraints are recorded so they are not lost before release; they are not
changed by this release-candidate phase:

- `O2EM-NG.vcxproj` currently uses absolute SDL include/library paths under
  `d:\Librarys\...` and an include path to `d:\Project\o2em` for `vdc.h`, outside
  the project directory.
- `third_party/pdfium` is populated by `tools/get_pdfium.ps1`, which downloads a
  fixed PDFium release (`chromium/7961`) but currently has
  `expectedSha256 = 'NOT_PINNED'` and does not verify the downloaded archive or
  DLL hash.
- The SDL DLL sources in the manifest are absolute paths to the owner's SDK
  installation; adjust or replace them with reproducible local inputs before
  building on another machine.

Local candidate packaging and isolated tests are prepared for the GitHub release
draft; nothing has been published as a GitHub release. The prepared attachments
under `D:\Project\O2EM-NG-ReleaseWork\v5.1.0-final\candidates\` were verified
with copied test data for package/ZIP content, seed and manual hashes, privacy
exclusions, clean extraction/start, copied media/catalogue view and Voice
loading. The owner-created Setup ZIP was verified to contain exactly one
Setup.exe that is byte-identical to the separate Setup.exe attachment. On this
host no Windows Sandbox or isolated Windows profile/registry was available and
an ordinary v5.0.2 installation exists; to protect it, the production installer
itself was not executed against the host. Its archive was inspected and the
same Inno Setup rules were tested safely with a unique-AppId, unique-shortcut
test-harness build on copied older data. A real clean/upgrade run of the final
production Setup.exe in a fully isolated environment remains a publication
gate. Before public release, complete the media-rights release gate, publish
only after explicit owner approval, and show the owner-supplied OUT NOW poster
in the public README only once the release and downloads are actually
available. The website is handled in a separate phase.
