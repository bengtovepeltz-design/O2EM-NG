#pragma once

#include <string>

struct GameInfo;

// G7000 / G7400 cartridge compatibility for the Game Information panel.
//
// This is deliberately a small, read-only model:
//   * per-ROM compatibility is resolved from verified catalogue data,
//   * optional per-game METADATA overrides can refine it,
//   * unknown titles stay Unknown instead of being guessed.
enum class ConsoleCompatibilityState
{
    Unknown = 0,
    Compatible,
    Incompatible
};

enum class ConsoleTarget
{
    None = 0,
    G7000,
    G7400
};

struct ConsoleCompatibility
{
    ConsoleCompatibilityState g7000 = ConsoleCompatibilityState::Unknown;
    ConsoleCompatibilityState g7400 = ConsoleCompatibilityState::Unknown;
    // Whether the selected ROM actually carries enhanced G7400 Plus graphics.
    // Unknown is kept for unclassified homebrew/special hardware.
    ConsoleCompatibilityState plusGraphics = ConsoleCompatibilityState::Unknown;
    // Console whose BIOS should be offered as the default for this ROM.
    ConsoleTarget preferred = ConsoleTarget::None;
    // True when the states come from a verified catalogue entry or metadata,
    // false when they come from the conservative official-ROM rule.
    bool verified = false;
    // Optional user/metadata note; when non-empty it replaces the generated
    // explanation text in Game Information.
    std::string graphicsNote;
};

// Resolves compatibility for the actually selected ROM version (the '+'
// suffix is part of the identity and is never inferred from the plain title).
ConsoleCompatibility ResolveConsoleCompatibility(const GameInfo& game);

// True when the selected ROM is the Videopac+ version of a title (catalogue
// ID ending in '+', or the ROM classification flag).
bool GameUsesPlusGraphics(const GameInfo& game);

// "G7000" / "G7400" / "" for UI text.
const char* ConsoleTargetName(ConsoleTarget target);
