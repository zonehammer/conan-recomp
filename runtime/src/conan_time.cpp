// Conan above 30 FPS: enemies and movement at the game's own speed
// (high_fps_fix; launcher and F1 > Performance).
//
// The game was made for exactly 30 frames a second, and three things in it
// count frames instead of time. This file only acts above 30 FPS: at 30, in
// videos and in 30 FPS cutscenes the game's own code runs untouched.
//
// 1. The enemies' decisions. sub_821D2F90 runs every enemy's brain once a
//    frame. A brain works a virtual controller: buttons, and a stick whose push
//    comes from a steering speed (steering object, brain + 992: speed + 120,
//    push + 272). sub_821EF388 halves that speed every frame and then
//    accelerates by the frame's time, which balances at a full push at 30 FPS
//    but at 61% at 60, 33% at 120 and 17% at 240; under 10% the character
//    ignores the stick. Circling enemies also roll one chance in 33 a frame to
//    stop (sub_821D7090). So the brains run 30 times a second, as on the
//    console, with that time as their frame time (they read timer + 344 and
//    + 348 only). In between, the virtual controllers keep what they hold.
//    Characters, animation and physics still run every frame.
//
// 2. Physics. Characters are moved with a velocity, this frame's animation
//    movement x 1 / frame time, but sub_8225D238 rounds the time physics runs
//    for up to whole 1/60 s steps: twice as far at 120 FPS, and for any 17 ms
//    frame at 60. Physics now runs for the frame's own time, in equal steps no
//    longer than 1/60 s.
//
// 3. The clock. The frame timer (sub_824AF160, object at 0x82B81298) keeps
//    whole milliseconds and drops the rest: 16.67 ms counts as 16. The frame
//    time in seconds is now exact, and the whole milliseconds carry what is
//    left over to the next frame.
//
// CONAN_OLD_ENEMIES=1, CONAN_OLD_PHYSICS=1 and CONAN_OLD_CLOCK=1 each put one
// of the three back, to find out which one a problem comes from.
#include "game.h"

#if GAME_CONAN
#include "kernel/kernel.h"
#include "log.h"
#include "options.h"
#include "ppc_context.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

using namespace wet;

extern "C" void __imp__sub_821D2F90(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_8225D238(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_82260078(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_82261B30(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_82324810(PPCContext& ctx, uint8_t* base);
extern "C" void __imp__sub_824AF160(PPCContext& ctx, uint8_t* base);

namespace
{
    // The game's frame timer.
    constexpr uint32_t kTimer = 0x82B81298;
    constexpr uint32_t kFixedMs = 16;        // set: this many ms a frame, whatever passed
    constexpr uint32_t kMsPerTick = 24;
    constexpr uint32_t kLastTicks = 32;
    constexpr uint32_t kRealTotalMs = 44, kRealTotal = 48, kRealMs = 52, kRealDt = 56, kRealInv = 60, kRealScale = 64;
    constexpr uint32_t kRealPaused = 324;
    constexpr uint32_t kGameTotalMs = 336, kGameTotal = 340, kGameMs = 344, kGameDt = 348, kGameInv = 352;
    constexpr uint32_t kGamePaused = 612, kSpeed = 620, kSpeed2 = 632, kFixedFrame = 644;

    // Physics.
    constexpr uint32_t kPhysStep = 0x82A57168, kPhysStepInv = 0x82A5716C, kPhysRemaining = 0x82A57164;
    constexpr uint32_t kPhysWorld = 0x82A57158, kPhysStepping = 0x82A57174;
    constexpr double kLongestStep = 1.0 / 60.0;
    constexpr int kMostSteps = 6;            // a frame, as in the game

    // The enemies' brains.
    constexpr uint32_t kBrains = 0x82A3CE28, kBrainCount = 0x82A3D228;
    constexpr double kThink = 1.0 / 30.0;

    float LdF(uint32_t a) { uint32_t u = Ld32(a); float f; std::memcpy(&f, &u, 4); return f; }
    void StF(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); St32(a, u); }
    uint64_t Ld64(uint32_t a) { return uint64_t(Ld32(a)) << 32 | Ld32(a + 4); }

    bool Env(const char* name) { return std::getenv(name) != nullptr; }
    const bool s_oldEnemies = Env("CONAN_OLD_ENEMIES"), s_oldPhysics = Env("CONAN_OLD_PHYSICS"), s_oldClock = Env("CONAN_OLD_CLOCK");

    // Decided once a frame, by the timer, so a frame never mixes the two.
    bool s_on = false;

    // One of the timer's two clocks: exact seconds, whole ms with a carry.
    struct Clock
    {
        double left = 0;
        void Set(double ms, uint32_t oldTotal, uint32_t msAt, uint32_t totalMsAt, uint32_t totalAt, uint32_t dtAt, uint32_t invAt)
        {
            ms = std::clamp(ms, 0.1, 1000.0);
            left += ms;
            // Never 0, as in the game: code divides by it.
            const uint32_t whole = uint32_t(std::clamp(std::floor(left), 1.0, 1000.0));
            left = std::clamp(left - whole, -1.0, 1.0);
            St32(msAt, whole);
            St32(totalMsAt, oldTotal + whole);
            StF(totalAt, float(double(oldTotal + whole) * 0.001));
            StF(dtAt, float(ms * 0.001));
            StF(invAt, float(1000.0 / ms));
        }
    };
    Clock s_real, s_game;
    double s_thinkMsLeft = 0;

    int s_steps = 0;                         // this frame's physics steps, 0: the game's own

    double s_sinceReal = 0, s_sinceGame = 0; // since the brains last ran

    // ---- conan.log, every 10 s: do the enemies move as they should? ----
    struct Seen { float x, y, z; double at; };
    struct Report
    {
        std::chrono::steady_clock::time_point since = std::chrono::steady_clock::now();
        uint32_t frames = 0, thinks = 0, steps = 0, pushes = 0, most = 0;
        double push = 0, way = 0, time = 0;
    } s_report;
    double s_gameTime = 0;
    std::unordered_map<uint32_t, Seen> s_seen;   // by brain

    bool Object(uint32_t a) { return a >= 0x40000000u && a < 0xC0000000u && !(a & 3); }

    void LookAtEnemies()
    {
        s_report.thinks++;
        const uint32_t count = std::min(Ld32(kBrainCount), 256u);
        uint32_t pushing = 0;
        if (s_seen.size() > 512)
            s_seen.clear();
        for (uint32_t i = 0; i < count; i++)
        {
            const uint32_t brain = Ld32(kBrains + i * 4);
            if (!Object(brain))
                continue;
            const uint32_t steering = Ld32(brain + 992), body = Ld32(brain + 1040);
            if (!Object(steering) || !Object(body))
                continue;
            const float push = LdF(steering + 272);
            if (!(push > 0.0f && push <= 1.0f))
            {
                s_seen.erase(brain);
                continue;
            }
            pushing++;
            s_report.pushes++;
            s_report.push += push;
            const Seen now{ LdF(body + 352), LdF(body + 356), LdF(body + 360), s_gameTime };
            auto [it, first] = s_seen.try_emplace(brain, now);
            if (!first)
            {
                const Seen was = it->second;
                it->second = now;
                const double way = std::hypot(now.x - was.x, now.y - was.y, now.z - was.z), time = now.at - was.at;
                if (time > 0 && time < 0.5 && way < 3.0)   // (not put somewhere else)
                {
                    s_report.way += way;
                    s_report.time += time;
                }
            }
        }
        s_report.most = std::max(s_report.most, pushing);
    }

    void EndOfFrame()
    {
        Report& r = s_report;
        r.frames++;
        const auto now = std::chrono::steady_clock::now();
        const double seconds = std::chrono::duration<double>(now - r.since).count();
        if (seconds < 10)
            return;
        if (r.pushes)
            Log("Enemy timing (%s): %.1f frames/s, enemies think %.1f times/s, physics %.2f steps a frame; up to %u walking, "
                "stick push %.2f, speed %.2f a second",
                s_on ? "fix on" : options::HighFpsFix() ? "fix not needed" : "fix off", r.frames / seconds, r.thinks / seconds,
                double(r.steps) / r.frames, r.most, r.push / r.pushes, r.time > 0 ? r.way / r.time : 0.0);
        r = Report{};
        r.since = now;
    }

    void Decide()
    {
        const bool on = options::HighFpsFix() && options::Fps() > 30;
        if (on == s_on)
            return;
        s_on = on;
        s_real = s_game = Clock{};
        s_sinceReal = s_sinceGame = s_thinkMsLeft = 0;
        Log("High frame rate fix: %s (%d FPS)%s%s%s", on ? "on" : "off, the game's own timing", options::Fps(),
            on && s_oldEnemies ? ", without the enemies" : "", on && s_oldPhysics ? ", without physics" : "",
            on && s_oldClock ? ", without the clock" : "");
    }
}

// The frame timer (r3: the timer).
PPC_FUNC(sub_824AF160)
{
    const uint32_t timer = ctx.r3.u32;
    if (timer != kTimer)
    {
        __imp__sub_824AF160(ctx, base);
        return;
    }
    EndOfFrame();
    Decide();
    const uint64_t before = Ld64(kTimer + kLastTicks);
    const uint32_t realTotal = Ld32(kTimer + kRealTotalMs), gameTotal = Ld32(kTimer + kGameTotalMs);
    const bool fixed = Ld32(kTimer + kFixedMs) || Ld32(kTimer + kFixedFrame);
    __imp__sub_824AF160(ctx, base);
    if (s_on && !s_oldClock && !fixed)
    {
        const uint64_t ticks = Ld64(kTimer + kLastTicks);
        const double ms = double(ticks > before ? ticks - before : 0) * LdF(kTimer + kMsPerTick);
        if (!Ld32(kTimer + kRealPaused))
            s_real.Set(ms * LdF(kTimer + kRealScale), realTotal, kTimer + kRealMs, kTimer + kRealTotalMs, kTimer + kRealTotal,
                       kTimer + kRealDt, kTimer + kRealInv);
        if (!Ld32(kTimer + kGamePaused))
            s_game.Set(ms * LdF(kTimer + kSpeed) * LdF(kTimer + kSpeed2), gameTotal, kTimer + kGameMs, kTimer + kGameTotalMs,
                       kTimer + kGameTotal, kTimer + kGameDt, kTimer + kGameInv);
    }
    s_gameTime += LdF(kTimer + kGameDt);
}

// All enemies' brains, once a frame.
PPC_FUNC(sub_821D2F90)
{
    if (!s_on || s_oldEnemies || Ld32(kTimer + kGamePaused))
    {
        __imp__sub_821D2F90(ctx, base);
        LookAtEnemies();
        return;
    }
    const double frame = LdF(kTimer + kRealDt);
    s_sinceReal += frame;
    s_sinceGame += LdF(kTimer + kGameDt);
    if (s_sinceReal < kThink - 0.002)        // (frames are never exactly even)
        return;
    // A 30th of a second, or a longer frame's own time. By the real clock: in
    // slow motion the console's brains still ran every frame, with less time.
    const double think = frame >= kThink ? s_sinceReal : kThink;
    const double speed = s_sinceReal > 0 ? s_sinceGame / s_sinceReal : 1.0;
    s_sinceReal -= think;
    s_sinceGame = s_sinceReal * speed;
    const double dt = std::clamp(think * speed, 0.0001, 1.0);
    s_thinkMsLeft += dt * 1000.0;
    const uint32_t ms = uint32_t(std::clamp(std::floor(s_thinkMsLeft), 1.0, 1000.0));
    s_thinkMsLeft = std::clamp(s_thinkMsLeft - ms, -1.0, 1.0);

    const uint32_t frameMs = Ld32(kTimer + kGameMs), frameDt = Ld32(kTimer + kGameDt), frameInv = Ld32(kTimer + kGameInv);
    St32(kTimer + kGameMs, ms);
    StF(kTimer + kGameDt, float(dt));
    StF(kTimer + kGameInv, float(1.0 / dt));
    __imp__sub_821D2F90(ctx, base);
    St32(kTimer + kGameMs, frameMs);
    St32(kTimer + kGameDt, frameDt);
    St32(kTimer + kGameInv, frameInv);
    LookAtEnemies();
}

// How long physics runs for this frame, and its inverse.
PPC_FUNC(sub_8225D238)
{
    __imp__sub_8225D238(ctx, base);
    s_steps = 0;
    const double dt = LdF(kTimer + kGameDt);
    if (!s_on || s_oldPhysics || !(dt > 1.0e-6))
        return;
    // (a frame a hair over 1/60 s is still one step)
    s_steps = std::clamp(int(std::ceil(dt / kLongestStep - 0.1)), 1, kMostSteps);
    const double time = std::min(dt, kMostSteps * kLongestStep);
    StF(kPhysStep, float(time));
    StF(kPhysStepInv, float(1.0 / time));
}

// Runs physics for that long (r3: a time to run for instead, or 0).
PPC_FUNC(sub_82261B30)
{
    const uint32_t given = ctx.r3.u32;
    if (!given)
    {
        __imp__sub_82260078(ctx, base);      // works the time out once a frame
        const double time = ctx.f1.f64;
        if (s_steps && time > 0)
        {
            const double step = time / s_steps;
            St32(kPhysStepping, 1);
            for (int i = 0; i < s_steps; i++)
            {
                StF(kPhysRemaining, float(time - step * i));
                ctx.r3.u64 = Ld32(kPhysWorld);
                ctx.f1.f64 = double(float(step));
                __imp__sub_82324810(ctx, base);
            }
            StF(kPhysRemaining, 0.0f);
            St32(kPhysStepping, 0);
            s_report.steps += s_steps;
            return;
        }
        s_report.steps += uint32_t(time * 60.0 + 0.5);
    }
    ctx.r3.u64 = given;
    __imp__sub_82261B30(ctx, base);
}
#endif
