// Conan: the game's own cheats (cheat_* options; launcher Cheats, F1 > Cheats).
//
// Conan has a cheat menu of its own: Master all moves, Free armour power, Song
// of Death always on and Invulnerable, each unlocked by playing (U_CHEAT_* in
// its unlock table). The menu's script variables nsi_cheatMasterAllMoves /
// nsi_cheatArmorPower / nsi_cheatSongOfDeath / nsi_cheatInvulnerable are read
// and written by sub_822B15C8 / sub_822B1778 as bits 0-3 of one word: the
// game's options object (pointer at 0x82A495D4) + 44. The game's code reads
// those bits to apply each cheat.
//
// Each frame (VdSwap) the bits the player turned on here are set in that word,
// so they work without unlocking them first. A cheat turned off here is cleared
// once, so the game's own menu still works for the rest.
#include "game.h"

#if GAME_CONAN
#include "log.h"
#include "kernel/kernel.h"
#include "options.h"

#include <cstdint>

namespace wet::cheats
{
    namespace
    {
        constexpr uint32_t kOptionsObject = 0x82A495D4;
        constexpr uint32_t kCheatWord = 44;
        uint32_t s_applied = 0;   // the bits this code set last time
    }

    void ApplyCheats()
    {
        uint32_t object = Ld32(kOptionsObject);
        if (object < 0x10000 || object >= 0xF0000000u)
            return;
        uint32_t want = 0;
        for (int i = 0; i < options::kCheatCount; i++)
            if (options::Cheat(i))
                want |= 1u << i;
        uint32_t word = Ld32(object + kCheatWord);
        uint32_t next = (word | want) & ~(s_applied & ~want);
        if (next != word)
        {
            St32(object + kCheatWord, next);
            Log("Cheats: the game's cheat bits %X -> %X (options object %08X)", word & 0xF, next & 0xF, object);
        }
        s_applied = want;
    }
}
#endif
