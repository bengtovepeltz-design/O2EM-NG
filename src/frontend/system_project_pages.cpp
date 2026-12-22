#include "system_project_pages.h"
#include "src/version.h"

namespace {

const char* kAbout = "O2EM-NG\n" O2EM_RELEASE_NAME " - v" O2EM_VERSION_STRING "\n\n"
    R"TXT(HERITAGE
O2EM-NG builds on O2EM, the Odyssey2 / Videopac emulator created by Daniel Boris in 1997 and developed by Andre de la Rocha and Arlindo M. de Oliveira. The original project's work and credits remain part of our heritage.

PRESERVATION AND PURPOSE
Developed by Bengt-Ove Peltz, O2EM-NG combines a practical Windows frontend with ongoing preservation of Philips Videopac and Magnavox Odyssey2 games, documentation and hardware knowledge. Its familiar Windows 95 presentation keeps the library, media and personal collection close at hand.

THE NG GENERATION
Beta 5 brings the NG machine architecture: a deterministic scheduler, MCS-48 processor, i8244/i8245 video, synchronized audio and integrated expansion hardware. The frontend and library data remain separate from the emulation engines.

SOURCE PROVENANCE
O2EM-NG contains original O2EM heritage, independently developed O2EM-NG components, permitted adaptations of MAME BSD-3-Clause source code and third-party libraries. The independently developed components include the MCS48-NG CPU, the NG machine architecture, the audio device, the WAV-based The Voice device and the C7010 Chess Module. Parts of the Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP implementations are adapted from MAME. See Docs/SOURCE_PROVENANCE.md and Docs/THIRD_PARTY_NOTICES.md.

HARDWARE AND MEDIA
The project includes G7000 / Odyssey2, G7400 / Videopac+, Jopac, C7010 Chess Module and The Voice support. BIOS and expansion firmware are supplied by the user. The v5.1.0 packages include the BoxArt, Manuals, SCREENSHOTS and Voice folders, the application user manual and the catalogue; media distribution rights are documented separately and must be confirmed before public release. The Open O2EM-NG User Manual button on this page opens the local Docs/O2EM-NG_User_Manual.pdf without using the internet. Compatibility varies by title and hardware feature; this is not a claim of perfect emulation.

PROJECT AND COPYRIGHT
O2EM-NG development: Copyright (c) 2026 Bengt-Ove Peltz. Official source, releases and issue tracker: github.com/bengtovepeltz-design/O2EM-NG (link above).

Original O2EM material retains its Clarified Artistic License and original notices. MAME-adapted portions retain the BSD-3-Clause notice. See Docs/COPYRIGHTS.txt, Docs/Licenses/, Docs/CREDITS.md and Docs/SOURCE_PROVENANCE.md. Credits and Special Thanks remain available on their own pages.)TXT";


const char* kCredits = R"TXT(O2EM-NG DEVELOPMENT

Bengt-Ove Peltz
O2EM-NG Project
https://o2em-ng.eu

Project direction and independently developed O2EM-NG work:
- MCS48-NG Intel 8048 CPU implementation
- NG machine scheduler, timebase and modular architecture
- NG audio device
- C7010 Chess Module and NSC800 implementation
- NG cartridge mappers and bus integration
- Windows frontend, settings, import centre, media viewer and controller support
- Game Library, catalogue migration, My Real Collection, favorites, ratings and play history
- Build, packaging, release engineering, testing and documentation

Additional O2EM-NG contributors are recorded in the project Git history.


ORIGINAL O2EM PROJECT

O2EM Free Odyssey2 / Videopac+ Emulator
http://o2em.sourceforge.net/

Original copyright notice:
copyright 1996/1998 by Daniel Boris <dboris@comcast.net>
Developed by Daniel Boris, Andre de la Rocha and Arlindo Oliveira
Released under the Clarified Artistic License.

Original developers:
- Daniel Boris - creator of O2EM and original 8048/VDC emulation
- Andre de la Rocha - O2EM development from version 0.80
- Arlindo M. de Oliveira - O2EM development from version 1.16

Historical contributors and technical references:
- Mark Guttenbrunner (Manopac) - original O2EM work and Videopac/Odyssey2 hardware research
- Soren Gust - hardware documentation, MegaCART, Videopac+ research and compatibility work
- Heitor Barcellos - original O2EM Launcher frontend

These contributors are acknowledged for their work and are not listed here as copyright holders unless separately established.


MAME PROJECT AND CONTRIBUTORS

MAME - Multiple Arcade Machine Emulator
https://www.mamedev.org/

Parts of the O2EM-NG Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP implementations have been adapted from MAME's BSD-3-Clause licensed source code. The surrounding O2EM-NG implementations are restructured; this is not a copy of the complete MAME files.

Reference: MAME 0.289, commit 6512b9adc62a2458c412342268f500f8489edb95
  src/devices/video/i8244.cpp / i8244.h
  src/devices/video/ef9340_1.cpp / ef9340_1.h

MAME copyright holders:
- Peter Trauner - Intel 8244/8245 VDC
- Wilbert Pol - Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP
- hap - Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP

Additional acknowledgement:
- Kevin Horton - acknowledged in the MAME i8244 source

MAME is a registered trademark of Gregory Ember. O2EM-NG is not affiliated with, endorsed by, or sponsored by MAME or its contributors.


THIRD-PARTY SOFTWARE

SDL3, SDL3_image, SDL3_ttf - Sam Lantinga and SDL contributors - zlib license
PDFium - PDFium Authors - MIT and third-party notices
Microsoft Visual C++ runtime - Microsoft Corporation - Microsoft license terms
SQLite - public domain; Windows winsqlite3.dll is a system component and is not redistributed

Complete notices: Docs/THIRD_PARTY_NOTICES.md and Docs/Licenses/


COPYRIGHT, LICENSING AND SOURCE PROVENANCE

O2EM-NG contains original O2EM heritage, independently developed O2EM-NG code, permitted MAME BSD-3-Clause adaptations and third-party libraries.

Project documents:
- Docs/COPYRIGHTS.txt
- Docs/CREDITS.md
- Docs/SOURCE_PROVENANCE.md
- Docs/THIRD_PARTY_NOTICES.md
- Docs/Licenses/

Repository: https://github.com/bengtovepeltz-design/O2EM-NG
Original O2EM: http://o2em.sourceforge.net/
MAME: https://www.mamedev.org/

Special Thanks are listed on their own page.)TXT";

const char* kSpecialThanks = R"TXT(Videopac and Odyssey2 communities

Collectors and archivists

Mark Guttenbrunner (Manopac)
For his extensive work on the original O2EM emulator and his invaluable contributions to understanding and preserving the Philips Videopac/Odyssey2 hardware. His research and emulation work remains an important technical reference for O2EM-NG.

Brian Dehli - Tvspil.dk
For his generous support of the O2EM-NG project, including assistance in locating rare Videopac documentation, sharing his extensive knowledge, and contributing original Videopac cartridges and other physical reference material for preservation and testing. His long-standing dedication to preserving Philips Videopac hardware, games and history through Tvspil.dk - and his remarkable generosity and willingness to help - are sincerely appreciated.

Soren Gust
For his important technical contributions to O2EM and the wider Videopac community, including detailed hardware documentation, emulator patches, MegaCART bank-switching support, Videopac+ research and numerous improvements to compatibility and accuracy. Parts of his work remain part of the technical heritage inherited by O2EM-NG, and his documentation continues to be a valuable reference for understanding the Philips Videopac hardware.

Beta testers and community reporters
For testing games, hardware configurations, controllers and edge cases, and for reporting reproducible issues.

These acknowledgements recognise research, documentation, testing and technical assistance. They are not statements of copyright ownership unless a separate copyright notice establishes that status.)TXT";

const char* kRoadmap = R"TXT(BETA 5 - v5.1.0 LOCAL RELEASE CANDIDATE

O2EM-NG is a Windows emulator for the Philips Videopac and Magnavox
Odyssey2. This page describes what the emulator can do today, what remains
before a public release, what is limited or deferred, and what may come later.
v5.1.0 is built and tested locally as a release candidate but is not published.

IMPLEMENTED FEATURES

Beta 5 foundations (built across the Beta 5 cycle, not all new in v5.1.0)
- NG emulation core: an 8048-family MCS48-NG CPU, a deterministic scheduler,
  NG video and audio devices, shared G7000 / Odyssey2 support and a separate
  G7400 machine profile.
- G7400 / Videopac+ graphics: the EF9340/EF9341 Plus layer, character memory
  and transparency. Helicopter Rescue+ runs correctly and no longer freezes.
- C7010 Chess Module: support for the chess cartridge and its NSC800
  firmware. Complete and accepted by the project owner; not open work.
- Game Library, catalogue, My Real Collection, favorites, personal ratings,
  play history, media viewer and controller support.

New or completed for v5.1.0
- The Voice (WAV-based): optional speech support for games that use the
  module. WAV samples are read from the Voice folder and mixed with game
  audio. Settings provides an Enabled checkbox, Voice Volume (0, 20, 40, 60,
  80 or 100 percent) and a loaded-sample status. The existing WAV-based
  The Voice is included; its raspy synthesized character is accepted and is
  not a release blocker. Native Voice is a separate feature and is not
  integrated.
- Per-game Region Override: choose Global, PAL or NTSC for an individual
  game. The choice applies at launch and never changes the saved global
  region. G7400 hardware stays PAL; an NTSC request is shown as a request.
- ROM Edition metadata: Other / Unknown, Videopac - Europe, Odyssey2 - USA
  and Odyssey - Brazil.
- G7000 / G7400 / Videopac+ compatibility metadata with BIOS guidance and
  a preferred BIOS hint when a title needs a specific console.
- Game Data: fixed GAME IDENTITY block with Database ID, Videopac No., ROM
  File, resolved Box Art File and full path; grouped GAME INFORMATION,
  COMPATIBILITY and ADDITIONAL INFORMATION fields; mouse-wheel scrolling;
  RESET COMPAT. and EXPORT COMPAT. (GAMEDATA/console_overrides.csv).
- Application manual: the About page has an Open O2EM-NG User Manual button.
  It opens the local Docs/O2EM-NG_User_Manual.pdf relative to the executable
  in the Windows default PDF viewer, independent of the working directory,
  needs no internet, and reports a clear error if the file is missing or cannot
  be opened. The game Manual tab is unchanged. The button and the approved PDF
  were verified and accepted by the project owner.
- Screenshot and video matching: each game resolves only media belonging to its
  stable catalogue identity, whether or not its ROM file is installed. Unlinked
  files are ignored, an empty ROM path no longer matches the whole folder, and
  the viewer and totals count only matched items. The official catalogue remains
  visible when ROMS is empty; red numbers mark games whose ROM is not installed.


CURRENT STATUS - v5.1.0 LOCAL RELEASE CANDIDATE

- Local Debug x64 and Release x64 builds with the media-matching correction,
  the owner-approved updated manual PDF and the current media/database seed
  were built and verified in separate work and output directories.
- New local portable ZIP and Windows x64 installer candidates, with a separate
  manual PDF annex and SHA-256 lists, were generated under the release work
  folder and verified with copied test data for package content, privacy
  exclusions, clean portable start, catalogue/media view and Voice loading.
- Earlier local ZIP and Windows x64 installer candidates (built before the
  media-matching correction) are preserved for comparison and are not for
  publication.
- On this host the production installer was not run against the ordinary
  v5.0.2 installation/registration because no Windows Sandbox was available;
  its payload and the same install rules were tested via a unique-AppId
  harness. The real upgrade test from the ordinary installed v5.0.2 release,
  owner final test/approval and confirmation of the media/Voice
  distribution-rights basis remain before public release. v5.1.0 has no
  release date and is not published.


KNOWN LIMITATIONS & DEFERRED WORK

- Puzzle Piece Panic! does not draw its playfield objects. The cause was not
  established, the investigation ended after stage 3Q, and the work is
  deferred. No fix is scheduled for v5.1.0.
- Flash Point still differs slightly from the reference in a G7000 pixel
  comparison.
- Some Videopac+ static characters may be oriented differently from MAME.
- G7400 games always run in PAL. A per-game NTSC choice cannot change the
  G7400 timing.
- Audio is greatly improved but not yet subjectively perfect. The Voice's
  raspy synthesized character is accepted for v5.1.0.
- C7010 support is complete and accepted by the project owner; NSC800
  timing remains an approximate instruction budget.
- Native Voice (synthesized speech) is separate from the included WAV-based
  The Voice and is not integrated in v5.1.0.
- C7420 Home Computer firmware is detected in Settings, but emulation is not
  part of this release.
- Edit Game Data caret/text-selection polish remains a minor usability item.


FUTURE DEVELOPMENT

Confirmed plans
- Further G7000 / G7400 emulation accuracy.
- C7420 Home Computer support. Firmware detection exists; emulation does not.
- Library search and a thumbnail gallery.

Under consideration, not commitments
- Native Voice as a separate, non-WAV speech implementation.
- Additional homebrew compatibility as titles are tested.
- Automatic update checks and downloads (self-updater Phase 3).)TXT";

// Release Notes has a current local-release-candidate section followed by the
// published release history. Each section is pinned to the release it
// describes; src/version.h drives the About page and the window title.
const char* kReleaseNotes =
    "O2EM-NG Beta 5 - v5.1.0\n"
    "LOCAL RELEASE CANDIDATE - NOT PUBLISHED\n\n"
    "This build is a locally built and tested v5.1.0 release candidate. It is\n"
    "not a public release; publication requires project-owner approval and\n"
    "confirmation of the media/Voice distribution-rights basis. The media-\n"
    "matching correction and the owner-approved updated manual PDF are included\n"
    "in the new local Debug/Release, portable ZIP and installer candidates;\n"
    "owner final testing and the real upgrade test from v5.0.2 remain.\n\n"
    "NEW IN V5.1.0\n\n"
    "- The Voice (WAV-based): optional speech samples from the Voice folder,\n"
    "  mixed with game audio; Enabled and Voice Volume (0, 20, 40, 60, 80 or\n"
    "  100 percent) controls in Settings; loaded-sample status. The existing\n"
    "  WAV-based The Voice is included, and its raspy synthesized character is\n"
    "  accepted and not a release blocker. Native Voice is separate and not\n"
    "  integrated.\n"
    "- Per-game Region Override (Global / PAL / NTSC). It overrides the region\n"
    "  for one launch and never changes the saved global region. G7400 stays\n"
    "  PAL; an NTSC request is shown as a request.\n"
    "- ROM Edition metadata: Other / Unknown, Videopac - Europe, Odyssey2 - USA\n"
    "  and Odyssey - Brazil.\n"
    "- G7000 / G7400 / Videopac+ compatibility metadata with BIOS guidance and\n"
    "  a preferred BIOS hint.\n"
    "- Game Data shows the Database ID, resolved Box Art file and full media\n"
    "  path, and groups fields under GAME INFORMATION, COMPATIBILITY and\n"
    "  ADDITIONAL INFORMATION.\n"
    "- RESET COMPAT. clears compatibility and Videopac+ overrides and returns\n"
    "  the per-game region to Global; EXPORT COMPAT. writes saved console\n"
    "  overrides to GAMEDATA/console_overrides.csv.\n"
    "- The About page has an Open O2EM-NG User Manual button that opens the\n"
    "  local Docs/O2EM-NG_User_Manual.pdf relative to the executable in the\n"
    "  default PDF viewer, independent of the working directory. It needs no\n"
    "  internet and reports a clear error if the file is missing or cannot be\n"
    "  opened. The button and approved PDF were verified and owner-accepted;\n"
    "  the game Manual tab remains unchanged.\n"
    "- Media matching: each game resolves only its own screenshots and videos\n"
    "  from stable catalogue/file identity, with or without an installed ROM.\n"
    "  Unlinked files are ignored and counters count only matched items. The\n"
    "  official catalogue remains visible when ROMS is empty; red numbers mark\n"
    "  games whose ROM is not installed.\n\n"
    "IMPROVEMENTS AND FIXES\n\n"
    "- Game Data is grouped and scrolls with the mouse wheel; consistent\n"
    "  columns and in-place toggles are used.\n"
    "- The genre fallback no longer copies the platform or ROM category.\n"
    "- Cover coverage expanded with explicit regional aliases; verified\n"
    "  year/publisher corrections were applied.\n"
    "- Saving the editor updates only the fields that were changed.\n"
    "- C7010 Chess Module support is complete and accepted by the project\n"
    "  owner; no open C7010 work is part of v5.1.0.\n\n"
    "KNOWN LIMITATIONS\n\n"
    "- Puzzle Piece Panic! does not draw its object layer; the cause was not\n"
    "  established and the work is deferred. No fix is scheduled for v5.1.0.\n"
    "- Flash Point remains the single G7000 pixel-perfect comparison difference.\n"
    "- Videopac+ static-character orientation follows the readable legacy/BIOS\n"
    "  convention; MAME renders the same static charset mirrored.\n"
    "- The G7400 hardware profile is PAL. A per-game NTSC request is shown as a\n"
    "  request and does not change the active G7400 timing.\n"
    "- Audio is greatly improved but not subjectively perfect; The Voice's\n"
    "  raspy synthesized character is accepted for this release.\n"
    "- Native Voice (synthesized speech) is separate from the included WAV-\n"
    "  based The Voice and is not integrated in v5.1.0.\n"
    "- C7420 firmware detection exists in Settings, but C7420 emulation is not\n"
    "  included.\n"
    "- Edit Game Data caret/text-selection polish remains a minor item.\n\n"
    "RELEASE STATUS\n\n"
    "- Local Debug x64 and Release x64 builds with the media-matching correction\n"
    "  were built and tested locally; the matching fix is verified with and\n"
    "  without installed ROM files on copied test data, and the official\n"
    "  catalogue remains visible without ROMs with red missing-ROM numbers.\n"
    "- New local portable ZIP and Windows x64 installer candidates include the\n"
    "  corrected build, owner-approved manual PDF, current media and seed. The\n"
    "  production installer was not run against the host's ordinary v5.0.2\n"
    "  installation because no Windows Sandbox was available; its payload and\n"
    "  the same install rules were tested with a unique-AppId harness.\n"
    "- Earlier local ZIP/installer candidates (before this correction) are kept\n"
    "  for comparison and are not for publication.\n"
    "- Not published. Before public release: owner final test/approval, the real\n"
    "  upgrade test from v5.0.2, and confirmation of media/Voice distribution\n"
    "  rights. v5.1.0 has no release date and is not published.\n\n"
    "------------------------------------------------------------------------\n\n"
    "O2EM-NG Beta 5 - v5.0.2 Licensing & Attribution Update\n\n"
    R"TXT(This is a licensing, copyright, attribution and source-provenance update. The NG emulation engines, C7010 support, audio, video, timing, input, databases and collections are unchanged.

What's new in v5.0.2:

- Restored the original O2EM copyright notice and Clarified Artistic License section 3 modification notices.
- Added the complete MAME BSD-3-Clause notice for the adapted Intel 8244/8245 VDC and Thomson EF9340/EF9341 VPP portions.
- Added third-party notices and licence texts, including SDL3_ttf and the Microsoft Visual C++ runtime notice.
- Added Docs/SOURCE_PROVENANCE.md with component-level provenance.
- Added Docs/CREDITS.md as the canonical credits source.
- Expanded the About, Credits and Special Thanks pages.
- Added a root LICENSE index and a root README.
- Added a dedicated Credits page on the official website.
- Documented embedded character ROM provenance, including the identical original O2EM cset.c table.

Compatibility:

- Existing v5.0.0 and v5.0.1 installations upgrade in place.
- User database, My Real Collection, favorites, ratings, play history, settings, ROMs, BIOS and media are preserved.

Known unresolved questions:

- Copyright status of original hardware character data.
- Rights position for gameplay screenshots and videos in packages.
- Microsoft Visual C++ redistributable notice requirements.

These are documented in Docs/SOURCE_PROVENANCE.md. They do not change emulation behaviour.

Older release history remains available in Docs/CHANGELOG.md.)TXT";

} // namespace

std::vector<ProjectPage> BuildSystemProjectPages()
{
    return {
        { "about", "About", kAbout, 0 },
        { "credits", "Credits", kCredits, 1 },
        { "special_thanks", "Special Thanks", kSpecialThanks, 2 },
        { "roadmap", "Roadmap", kRoadmap, 3 },
        { "release_notes", "Release Notes", kReleaseNotes, 4 },
    };
}
