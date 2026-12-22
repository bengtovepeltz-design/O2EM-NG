#pragma once
// Per-game launch region resolution.
//
// The global setting is never modified. A game-level override is a request for
// this launch only; the existing AUTO classifier still runs when the game is
// set to Global and the global setting is AUTO.

#include "game_info.h"
#include "../../settings.h"

inline RegionMode ResolveGameRegion(const GameInfo& game,
                                    RegionMode globalRegion)
{
    switch (game.regionOverride)
    {
    case 1: return RegionMode::PAL;
    case 2: return RegionMode::NTSC;
    default: return globalRegion;
    }
}
