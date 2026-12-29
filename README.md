<p align="center"><img src="docs/banner.jpg" alt="Conan Recompiled, native PC port" width="100%"></p>

<h1 align="center">Conan Recompiled</h1>

<p align="center">A native Windows port of <b>Conan</b> (Xbox 360, 2007), built from your own disc.</p>

<p align="center">
  <a href="https://github.com/zonehammer/conan-recomp/releases/latest"><img src="https://img.shields.io/github/v/release/zonehammer/conan-recomp?label=release&color=b3121d" alt="Latest release"></a>
  <a href="https://github.com/zonehammer/conan-recomp/actions/workflows/windows.yml"><img src="https://img.shields.io/github/actions/workflow/status/zonehammer/conan-recomp/windows.yml?branch=main&label=build" alt="Build status"></a>
  <img src="https://img.shields.io/badge/Windows-10%20%7C%2011-3c3c40" alt="Windows 10 and 11">
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-MIT-8a929c" alt="MIT licence"></a>
</p>

<p align="center">
  <a href="https://github.com/zonehammer/conan-recomp/releases/latest"><b>Download</b></a> ·
  <a href="#screenshots">Screenshots</a> ·
  <a href="#features">Features</a> ·
  <a href="#installing-windows-1011-64-bit">Installing</a> ·
  <a href="#linux-bazzite-steam-deck">Linux</a> ·
  <a href="https://github.com/zonehammer/conan-recomp/issues">Report a problem</a>
</p>

<p align="center">
  <a href="https://ko-fi.com/zonehammer"><img src="docs/ko-fi.svg" alt="Brought back a favourite? These ports are free. If you're having fun, buy me a coffee and help fuel the next one: ko-fi.com/zonehammer" width="100%"></a>
</p>

> [!IMPORTANT]
> **This repository contains no game data.** You need your own copy of Conan for Xbox 360
> (title ID `545107DA`). Setup extracts your disc and builds the game on your PC.

## Screenshots

The launcher:

| | |
|:---:|:---:|
| <img src="docs/screenshots/launcher-general.jpg" alt="Launcher, General page"> | <img src="docs/screenshots/launcher-display.jpg" alt="Launcher, Display page"> |
| <img src="docs/screenshots/launcher-graphics.jpg" alt="Launcher, Graphics page"> | <img src="docs/screenshots/launcher-filters.jpg" alt="Launcher, Filters page"> |
| <img src="docs/screenshots/launcher-performance.jpg" alt="Launcher, Performance page"> | <img src="docs/screenshots/launcher-controls.jpg" alt="Launcher, Controls page"> |

The game:

| | |
|:---:|:---:|
| <img src="docs/screenshots/arena.jpg" alt="Enemies close in on Conan in the ruins"> | <img src="docs/screenshots/fight.jpg" alt="An 8-hit combo"> |
| <img src="docs/screenshots/jungle.jpg" alt="Conan after a fight in the jungle"> | <img src="docs/screenshots/main-menu.jpg" alt="The main menu with PlayStation prompts"> |

At 32:9, with the HUD kept in the middle:

<img src="docs/screenshots/ultrawide.jpg" alt="The ruins at 32:9">

## Features

| | |
|---|---|
| **Frame rate** | 30 (the game's own), 40, 60, 120 and up to 360, or your monitor's rate. Above 30, enemies make their decisions 30 times a second, as on the console, and movement and the clock follow each frame's exact time |
| **Resolution** | 720p, 1440p or 4K, borderless fullscreen and a choice of monitor |
| **Ultrawide** | 21:9 and 32:9 with a wider view and nothing stretched. The HUD can stay 16:9 in the middle; menus and movies are shown 16:9 |
| **Field of view** | 60 to 130 degrees (the game's own is 90). Above 90 you may see objects pop in at the edges |
| **V-Sync and pacing** | Each frame is shown for the same number of screen refreshes when the frame rate divides evenly into your monitor's |
| **Filters** | A slider for each of the game's own effects: bloom, depth of field, colour filter, fog, outlines and camera shake, from none to double the game's own strength. An extra screen filter (film grain, drained, comic, CRT, vivid) can go on top |
| **Picture** | FXAA and SMAA, AMD FSR and CAS, NVIDIA NIS, 16x texture filtering, brightness, contrast, gamma and colour |
| **Handheld preset** | One button: 720p upscaled with AMD FSR at an even 40 FPS, with shaders built before play |
| **Controls** | Xbox and PlayStation controllers (DualSense Edge too) with vibration and a controller test, or keyboard and mouse with your own bindings. Every connected controller plays as Conan |
| **Button prompts** | A B X Y, PlayStation or keyboard / mouse, chosen when the game starts, or you pick |
| **Cheats** | The game's own, without unlocking them first: master all moves, free armour power, Song of Death always on and invulnerable. All off unless you turn them on |
| **Launcher and F1 menu** | Made for the game in forged bronze, leather and steel, with the same options in both. Both work with a controller (Back + Start opens the F1 menu) |
| **Saves** | Backed up when you start the game; back up and import from the launcher |
| **Achievements** | With pop-ups, and a list in the launcher and the F1 menu |
| **Languages** | English, French, German, Spanish and Italian |

## Status

**Early release (0.1.x).** The game boots, plays its videos and is playable, with sound, saves and achievements.
It has been tested through the first levels. Please [report](https://github.com/zonehammer/conan-recomp/issues)
what you find: **Report a bug** under Help in the launcher zips the logs for you.

Not tested yet: the whole game from start to finish.

## What's new

**0.1.13**
- **High frame rate fix:** enemies fight as they should above 30 FPS, and movement and the clock keep their normal
  speed at any frame rate. It is on by default.
- **New Filters page** with a slider for bloom, depth of field, the colour filter, fog, outlines and camera shake
  (0 to 200%, 100% = as designed), and a screen filter.
- **New launcher and F1 menu**, drawn for Conan. Every option is in both, and the launcher now works with a controller.
- New in the F1 menu: Reset to defaults, Shader cache and Build shaders first.
- The FPS counter shows again.
- Fast memory tracking is now off unless you turn it on: it could make textures or models glitch.
- V-Sync applies at once, and the handheld preset turns it on for even frame pacing.
- The fixes our newest recompilations have, in the recompiler, kernel and renderer. Shaders are built once more
  after this update.

Older versions: see the [releases](https://github.com/zonehammer/conan-recomp/releases).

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

## Linux (Bazzite, Steam Deck)

The game is built as a Windows program and runs with Proton. Nothing is installed system-wide, and no root is
needed: the script downloads what is missing into its own folder.

1. In Desktop Mode, open Konsole and run (with the path to your disc image):

   ```sh
   curl -LO https://raw.githubusercontent.com/zonehammer/conan-recomp/main/tools/setup_linux.py
   python3 setup_linux.py --iso ~/Games/Conan.iso
   ```

2. In Steam, choose Games > Add a Non-Steam Game and pick
   `~/Conan-Recomp/conan-recomp/build/windows/runtime/ConanLauncher.exe`.
3. In its Properties > Compatibility, force a Proton version. Then start it, press **Handheld preset** if you play on a
   handheld, and press **Play**.

To update later, run `python3 setup_linux.py` again. Your saves and settings stay.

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

The game is made native by **static recompilation**: its PowerPC code is translated to C++ and compiled
for x64, then run on a small runtime that plays the part of the console.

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

It is built on the runtime, launcher and tools of [WET Recompiled](https://github.com/zonehammer/wet-recomp), with
fixes from the later recomps:
[Blades of Time](https://github.com/zonehammer/BladesOfTime-Recomp),
[Viking: Battle for Asgard](https://github.com/zonehammer/VickingsBFA-Recomp),
[Lost Planet 2](https://github.com/zonehammer/LostPlanet2-Recomp),
[Fracture](https://github.com/zonehammer/Fracture-recomp) and others.

## Legal

Conan Recompiled's own code is released under the [MIT licence](LICENSE); the third-party
projects keep their own licences. This project contains no game code or assets and is
intended for people who own a legitimate copy of Conan. It is not affiliated with or
endorsed by THQ Nordic, Nihilistic Software or Conan Properties International. Conan is a
trademark of its respective owner.
