<p align="center"><img src="docs/banner.jpg" alt="Project Coco - Conan 2007 recomp, native PC port" width="100%"></p>

# Conan Recompiled

A work-in-progress native Windows port of **Conan** (Xbox 360, 2007) made by **static
recompilation**: the game's PowerPC code is translated to C++ and compiled for x64, then
run on a small runtime that plays the part of the console. Graphics and audio use
[Xenia](https://github.com/xenia-project/xenia)'s GPU and audio emulation; the
recompiler is [XenonRecomp](https://github.com/hedge-dev/XenonRecomp).

It is built on the runtime, launcher and tools of
[WET Recompiled](https://github.com/zonehammer/wet-recomp).

**This repository contains no game data.** You need your own copy of Conan (title ID
`545107DA`). The build extracts your disc and generates the C++ on your machine;
nothing derived from the game is ever committed.

## Status

**Early release (0.1.x).** The game boots, plays its videos and is playable (tested through the first levels) with
sound, saves and achievements. Expect bugs; please include `conan.log` with any
report (**Report a bug** under Help in the launcher zips the logs for you).

What's in it:

- Resolution 720p / 1440p / 4K, frame rate 30 up to 360 FPS (or your monitor's), V-Sync,
  borderless fullscreen and monitor choice.
- High frame rate fix (on by default): above 30 FPS the enemies make their decisions 30 times a second, as on the console, and movement and the clock follow each frame's exact time. Launcher or F1 > Performance.
- Ultrawide (21:9, 32:9): gameplay fills the screen with a wider view (Hor+), the HUD stays 16:9 in the middle, and menus and movies are shown 16:9.
- Field of view slider (launcher and F1 menu, 60-130, 90 = the game's own) to zoom the camera out or in. Above 90 you may see glitches, such as objects popping in or out at the screen edges or parts of levels the game never meant to show: set it back to 90 if something looks wrong.
- Anti-aliasing (FXAA, SMAA), AMD FSR / CAS and NVIDIA Image Scaling, 16x texture filtering,
  brightness / contrast / gamma / colour.
- A slider for each of the game's own effects, under Filters in the launcher and the F1 menu:
  bloom, depth of field, colour filter, fog, outlines and camera shake, from none to double the
  game's own strength (0 to 200%, 100% = as designed).
  An extra screen filter (film grain, drained, comic, CRT, vivid) can be laid over the picture.
- Keyboard and mouse (rebindable), any controller through SDL 2.30 (Xbox, DualShock 4,
  DualSense and DualSense Edge), vibration. Every connected
  controller plays as Conan (the one used last), so handhelds such as the ROG Ally and Steam
  Deck work without a sign-in prompt.
- Handheld preset (launcher and F1): one click for handheld PCs such as the ROG Ally (720p
  upscaled with AMD FSR, FXAA, 40 FPS, shaders built before play).
- Launcher and F1 menu made for the game: forged bronze, leather and steel, with the same sections,
  options and lettering in both. Both work with a mouse, a keyboard or a controller.
- Button prompts for Xbox, PlayStation or keyboard / mouse (automatic by default).
- Achievements with pop-ups, save backups, shader cache.
- The game's own cheats without unlocking them first, under Cheats in the launcher and the
  F1 menu: Master all moves, Free armour power, Song of Death always on and
  Invulnerable. Invulnerable reaches Conan when a level or checkpoint loads.
- The F1 menu works with a controller: hold **Back + Start** (View + Menu; Create + Options on
  a DualSense) to open or close it. D-pad or left stick moves, A picks, B goes back or closes,
  LB / RB change section, the right stick scrolls. The game doesn't see the controller while it's open.
- The launcher and the F1 menu save to the same `conan.ini`, so a setting changed in one shows
  in the other.

## What's new in 0.1.13

- New launcher and F1 menu, drawn for Conan: forged bronze, leather, steel and swords as sliders.
  Every option is in both, and the launcher now works with a controller too.
- New in the F1 menu: Reset to defaults, Shader cache and Build shaders first.
- Fast memory tracking is now off unless you turn it on: it could make textures or models glitch.
- High frame rate fix: enemies fight as they should above 30 FPS, and movement and the clock keep
  their normal speed at any frame rate.
- New Filters page with a slider for bloom, depth of field, the colour filter, fog, outlines and
  camera shake, and a screen filter.
- V-Sync applies at once, and the handheld preset turns it on for even frame pacing.
- The fixes our newest recompilations have, in the recompiler, kernel and renderer. Shaders are
  built once more after this update.

## Installing (Windows 10/11, 64-bit)

You need your own Conan disc image (tested with *Conan (World) (En,Fr,De,Es,It)*), or the
folder of an already extracted disc, and about 12 GB of free space.

1. Download **ConanSetup.exe** from the
   [latest release](https://github.com/zonehammer/conan-recomp/releases/latest).
2. Run it, choose your disc image (or extracted folder) and a folder to install to, and press
   **Install**. It downloads the build tools it needs (Git, CMake, Ninja, Clang, Python),
   gets this source code, extracts your disc and builds the game on your PC. The first build
   takes a while (10-30 minutes).
3. Start **Conan Recompiled** from the desktop shortcut: the launcher has the settings,
   then press **Play**. In game, F1 (or Back + Start on a controller) opens the settings overlay.

**Updates** under Help in the launcher gets and builds new releases; your
saves and settings stay.

## Building by hand

1. Install [Python 3](https://www.python.org/downloads/) (tick "Add python.exe to PATH"),
   [Git for Windows](https://git-scm.com), CMake and Ninja (`pip install cmake ninja`) and
   the latest **llvm-mingw** release (`llvm-mingw-<date>-ucrt-x86_64.zip` from
   [github.com/mstorsjo/llvm-mingw/releases](https://github.com/mstorsjo/llvm-mingw/releases)),
   unzipped with its `bin` folder on your `PATH`.
2. Build:

   ```bat
   git clone --recursive https://github.com/zonehammer/conan-recomp.git
   cd conan-recomp
   python tools\build.py --iso "D:\path\to\Conan.iso"
   ```

   This extracts the disc into `game\extracted`, recompiles `default.xex` into
   `generated\ppc` and builds everything.
3. Run `build\runtime\ConanLauncher.exe` (settings, then Play) or
   `build\runtime\ConanRecomp.exe`. Problems: include `conan.log` (next to the exe).

## How it works

1. `tools/prepare_game.py` extracts the disc into `game/extracted/`.
2. A patched XenonRecomp translates `default.xex` into C++ files in `generated/ppc/`,
   guided by `config/Conan_config.toml` and `config/Conan_switch_tables.toml`
   (`tools/fix_switch_bounds.py` sizes functions whose jump tables run past the
   analyser's estimate).
3. `runtime/` provides what the console did: guest memory, threads and synchronisation,
   files, input, achievements and the kernel/XAM functions.
4. The GPU commands the game submits run through Xenia's command processor and shader
   translator; XMA audio is decoded by Xenia's decoder and played with XAudio2.

## Credits

- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) (hedge-dev): the recompiler.
- [Xenia](https://github.com/xenia-project/xenia): GPU and audio emulation, and the
  reference for the console's behaviour.
- [SDL2](https://www.libsdl.org/), [Dear ImGui](https://github.com/ocornut/imgui),
  [FFmpeg](https://ffmpeg.org/), [NVIDIA Image Scaling](https://github.com/NVIDIAGameWorks/NVIDIAImageScaling).
- The menus' lettering: Alegreya and Cinzel, under the SIL Open Font Licence (`menu/fonts`).

## Legal

Conan Recompiled's own code is released under the [MIT licence](LICENSE); the third-party
projects keep their own licences. This project contains no game code or assets and is
intended for people who own a legitimate copy of Conan. It is not affiliated with or
endorsed by THQ Nordic, Nihilistic Software or Conan Properties International. Conan is a
trademark of its respective owner.
