// Conan: a strength for each of the game's own picture effects.
//
// The game's picture is made in one list of full-screen steps (sub_8254BE88 and
// the "Painters Edge" step before it). Each step has a settings block that the
// level fills in by name (bloom_intensity, HSV_Saturation, ...). Here a step
// runs with its settings scaled for that one call, and the block is put back
// after it. At 100% nothing is touched; the strength goes up to 200%.
//
//   Bloom           sub_82551030   bloom_intensity (0x82CBE778)
//   Depth of field  sub_825547A8   DepthOfField_Far_Amount (+40), _Near_Amount (+56)
//   Colour filter   sub_825522D0   the HSV_ values, towards "no change"
//   Outlines        sub_82552CB8   Outline_Scale (+16), the dark line round characters
//   Fog             sub_824E5E50   the fog table by distance: at 50% fog is where
//                                  it was at twice the distance, at 200% where it was at
//                                  half of it, at 0% there is none
//   Camera shake    sub_82284DD8   how far a shake moves the camera (f1)
//
// The tone mapping and the slow adaptation to bright and dark places are left
// alone: without them the scene can't be shown.
#include "game.h"

#if GAME_CONAN
#include "kernel/kernel.h"
#include "log.h"
#include "options.h"
#include "ppc_context.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>

using namespace wet;
using options::Effect;

extern "C" void __imp__sub_82284DD8(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_824E5E50(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_824E6160(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_82551030(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_825522D0(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_82552CB8(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_825547A8(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kBloomIntensity = 0x82CBE778;
    // Depth of field: where the blur starts and is full (32, 36 far; 48, 52 near), and how strong.
    constexpr uint32_t kDofFar = 40, kDofNear = 56, kDofFarFrom = 32, kDofNearFrom = 48;
    constexpr uint32_t kOutlineScale = 16;

    // HSV_ values and what each is when it changes nothing (the game's own starting values).
    struct Neutral
    {
        uint32_t offset;
        float value;
    };
    constexpr Neutral kColour[] = {
        { 16, 1 }, { 20, 1 }, { 24, 1 },   // PreScale
        { 28, 0 },                         // Hue
        { 32, 0 }, { 36, 0 }, { 40, 0 },   // Offset
        { 44, 1 },                         // Saturation
        { 48, 1 }, { 52, 1 }, { 56, 1 },   // PostScale
        { 64, 1 },                         // Contrast
        { 68, 0 },                         // Brightness
    };
    constexpr int kColours = int(std::size(kColour));

    // Depth fog: up to six ranges (near, far), drawn into a table that every object reads.
    constexpr uint32_t kFogRanges = 0x82C29724, kFogActive = 0x82C29720, kFogOn = 0x82C29830;
    constexpr uint32_t kFogNearPlane = 0x82A257E0;   // the camera the table was made for
    constexpr uint32_t kFogColourNear = 0x82C29760, kFogColourFar = 0x82C297C0;   // of each range, 16 bytes
    constexpr int kFogMost = 6, kFogValues = kFogMost * 2;
    int s_fogBuilt = 100;

    float LdF(uint32_t a) { uint32_t u = Ld32(a); float f; std::memcpy(&f, &u, 4); return f; }
    void StF(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); St32(a, u); }

    // One log line per effect, again when the level's values or the strength change.
    void Note(Effect effect, const char* format, ...)
    {
        static std::mutex s_lock;
        static std::string s_last[int(Effect::Count)];
        static int s_lines = 0;
        char text[256];
        va_list args;
        va_start(args, format);
        std::vsnprintf(text, sizeof(text), format, args);
        va_end(args);
        std::lock_guard lock(s_lock);
        std::string& last = s_last[int(effect)];
        if (last == text || s_lines >= 300)
            return;
        last = text;
        s_lines++;
        Log("Filters: %s at %d%%", text, options::EffectStrength(effect));
    }
}

PPC_FUNC(sub_82551030)
{
    const int strength = options::EffectStrength(Effect::Bloom);
    const float own = LdF(kBloomIntensity);
    Note(Effect::Bloom, "bloom %.3g", own);
    if (strength == 100)
        return __imp__sub_82551030(ctx, base);
    StF(kBloomIntensity, own * strength / 100.0f);
    __imp__sub_82551030(ctx, base);
    StF(kBloomIntensity, own);
}

PPC_FUNC(sub_825547A8)
{
    const uint32_t block = ctx.r3.u32;
    const int strength = options::EffectStrength(Effect::DepthOfField);
    const float farOwn = LdF(block + kDofFar), nearOwn = LdF(block + kDofNear);
    Note(Effect::DepthOfField, "depth of field far %.3g (%.4g to %.4g), near %.3g (%.4g to %.4g)", farOwn, LdF(block + 32), LdF(block + 36),
         nearOwn, LdF(block + 48), LdF(block + 52));
    if (strength == 100)
        return __imp__sub_825547A8(ctx, base);
    // At 0 the game skips the blur altogether. The blur can't be more than full (1): what is left
    // of a higher strength brings the far blur closer and the near blur further out.
    const float farWanted = farOwn * strength / 100.0f, nearWanted = nearOwn * strength / 100.0f;
    const float farNew = std::min(farWanted, std::max(farOwn, 1.0f)), nearNew = std::min(nearWanted, std::max(nearOwn, 1.0f));
    const float farMore = farNew > 0 ? farWanted / farNew : 1, nearMore = nearNew > 0 ? nearWanted / nearNew : 1;
    const float points[4] = { LdF(block + kDofFarFrom), LdF(block + kDofFarFrom + 4), LdF(block + kDofNearFrom), LdF(block + kDofNearFrom + 4) };
    StF(block + kDofFar, farNew);
    StF(block + kDofNear, nearNew);
    for (int i = 0; i < 2; i++)
    {
        StF(block + kDofFarFrom + i * 4, points[i] / farMore);
        StF(block + kDofNearFrom + i * 4, points[2 + i] * nearMore);
    }
    __imp__sub_825547A8(ctx, base);
    StF(block + kDofFar, farOwn);
    StF(block + kDofNear, nearOwn);
    for (int i = 0; i < 2; i++)
    {
        StF(block + kDofFarFrom + i * 4, points[i]);
        StF(block + kDofNearFrom + i * 4, points[2 + i]);
    }
}

PPC_FUNC(sub_825522D0)
{
    const uint32_t block = ctx.r3.u32;
    const int strength = options::EffectStrength(Effect::ColourFilter);
    float own[kColours];
    for (int i = 0; i < kColours; i++)
        own[i] = LdF(block + kColour[i].offset);
    Note(Effect::ColourFilter, "colour filter: before %.3g %.3g %.3g, hue %.3g, offset %.3g %.3g %.3g, saturation %.3g, after %.3g %.3g %.3g, contrast %.3g, brightness %.3g",
         own[0], own[1], own[2], own[3], own[4], own[5], own[6], own[7], own[8], own[9], own[10], own[11], own[12]);
    if (strength == 100)
        return __imp__sub_825522D0(ctx, base);
    for (int i = 0; i < kColours; i++)
    {
        float v = kColour[i].value + (own[i] - kColour[i].value) * strength / 100.0f;
        if (kColour[i].value == 1)   // a factor: past 100% it must not turn the colours round
            v = std::max(v, std::min(own[i], 0.0f));
        StF(block + kColour[i].offset, v);
    }
    __imp__sub_825522D0(ctx, base);
    for (int i = 0; i < kColours; i++)
        StF(block + kColour[i].offset, own[i]);
}

PPC_FUNC(sub_82552CB8)
{
    const uint32_t block = ctx.r3.u32;
    const int strength = options::EffectStrength(Effect::Outlines);
    const float own = LdF(block + kOutlineScale);
    Note(Effect::Outlines, "outlines %.3g, power %.3g", own, LdF(block + 20));
    if (strength == 100)
        return __imp__sub_82552CB8(ctx, base);
    StF(block + kOutlineScale, own * strength / 100.0f);
    __imp__sub_82552CB8(ctx, base);
    StF(block + kOutlineScale, own);
}

// Fills the fog table.
PPC_FUNC(sub_824E5E50)
{
    const int strength = options::EffectStrength(Effect::Fog);
    s_fogBuilt = strength;
    uint32_t own[kFogValues];
    for (int i = 0; i < kFogValues; i++)
        own[i] = Ld32(kFogRanges + i * 4);
    Note(Effect::Fog, "fog in %u ranges, the first from %.4g to %.4g", Ld32(kFogActive), LdF(kFogRanges), LdF(kFogRanges + 4));
    if (strength == 100)
        return __imp__sub_824E5E50(ctx, base);
    // Empty ranges leave the table as it is with the fog switched off.
    for (int i = 0; i < kFogValues; i++)
        StF(kFogRanges + i * 4, strength ? LdF(kFogRanges + i * 4) * 100.0f / strength : 0.0f);
    // Thicker fog ends nearer, and past its end there is none: one more range keeps its last
    // colour up to where it ended. With all six in use, the last one is stretched to there.
    const uint32_t active = Ld32(kFogActive);
    uint32_t spareNear[4], spareFar[4];
    const bool thicker = strength > 100 && active > 0 && active <= uint32_t(kFogMost);
    const bool extend = thicker && active < uint32_t(kFogMost);
    uint32_t last = 0;
    for (uint32_t i = 1; thicker && i < active; i++)
        if (LdF(kFogRanges + i * 8 + 4) > LdF(kFogRanges + last * 8 + 4))
            last = i;
    float end;
    std::memcpy(&end, &own[last * 2 + 1], 4);
    if (thicker && !extend)
        StF(kFogRanges + last * 8 + 4, end);
    if (extend)
    {
        StF(kFogRanges + active * 8, LdF(kFogRanges + last * 8 + 4));
        StF(kFogRanges + active * 8 + 4, end);
        for (int k = 0; k < 4; k++)
        {
            spareNear[k] = Ld32(kFogColourNear + active * 16 + k * 4);
            spareFar[k] = Ld32(kFogColourFar + active * 16 + k * 4);
            const uint32_t colour = Ld32(kFogColourFar + last * 16 + k * 4);
            St32(kFogColourNear + active * 16 + k * 4, colour);
            St32(kFogColourFar + active * 16 + k * 4, colour);
        }
        St32(kFogActive, active + 1);
    }
    __imp__sub_824E5E50(ctx, base);
    if (extend)
    {
        St32(kFogActive, active);
        for (int k = 0; k < 4; k++)
        {
            St32(kFogColourNear + active * 16 + k * 4, spareNear[k]);
            St32(kFogColourFar + active * 16 + k * 4, spareFar[k]);
        }
    }
    for (int i = 0; i < kFogValues; i++)
        St32(kFogRanges + i * 4, own[i]);
}

// Each frame: makes the fog table again when the camera's range changed. Another strength counts as that.
PPC_FUNC(sub_824E6160)
{
    if (Ld32(kFogOn) && options::EffectStrength(Effect::Fog) != s_fogBuilt)
        StF(kFogNearPlane, -1.0f);
    __imp__sub_824E6160(ctx, base);
}

// Starts a camera shake: r3 which one, r4 how long, f1 how strong.
PPC_FUNC(sub_82284DD8)
{
    Note(Effect::CameraShake, "camera shake %d, %d ms, %.3g", ctx.r3.s32, ctx.r4.s32, ctx.f1.f64);
    ctx.f1.f64 = float(ctx.f1.f64 * options::EffectStrength(Effect::CameraShake) / 100.0);
    __imp__sub_82284DD8(ctx, base);
}
#endif
