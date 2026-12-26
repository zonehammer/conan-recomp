// The options' pages, the same in the launcher and in the in-game F1 menu. Each side says how
// an option is read and changed (by its name in conan.ini) and adds what only it has.
#pragma once
#include "menu.h"

namespace menu
{
    struct Pages
    {
        std::function<int(const char*)> get;
        std::function<void(const char*, int)> set;
        bool inGame = false;
        std::function<void()> keyBindings;   // opens that page
        bool customFps = false;              // "Custom" is chosen: any rate, on a slider

        Row Tick(const char* name, const char* key, const char* help)
        {
            return Check(name, [this, key] { return get(key) != 0; }, [this, key](int v) { set(key, v); }, help);
        }
        Row Choice(const char* name, const char* key, std::vector<std::string> items, std::string help)
        {
            return List(name, std::move(items), [this, key] { return get(key); }, [this, key](int v) { set(key, v); }, std::move(help));
        }
        Row Bar(const char* name, const char* key, int lo, int hi, const char* unit, const char* help)
        {
            return Slide(name, lo, hi, unit, [this, key] { return get(key); }, [this, key](int v) { set(key, v); }, help);
        }
        // In the game, what only changes at the next start says so.
        std::string Next(const char* help) const { return std::string(help) + (inGame ? " From the next start." : ""); }

        std::vector<Section> All()
        {
            std::vector<Section> all;
            all.push_back({ "general", "General", "Language, button prompts and saves.", [this] {
                static const int kIds[] = { 0, 1, 3, 4, 5, 6 };
                return std::vector<Row>{
                    List("Language", { "Automatic (Windows)", "English", "Deutsch", "Fran\xC3\xA7" "ais", "Espa\xC3\xB1" "ol", "Italiano" },
                               [this] {
                                   for (int i = 0; i < 6; i++)
                                       if (kIds[i] == get("language"))
                                           return i;
                                   return 0;
                               },
                               [this](int v) { set("language", kIds[std::clamp(v, 0, 5)]); }, Next("Text and speech.")),
                    Choice("Button prompts", "button_prompts", { "Automatic", "A B X Y", "PlayStation", "Keyboard / mouse" },
                         inGame ? "The buttons the game shows, from its next start. Automatic follows what is connected." : "The buttons the game shows. Automatic follows what is connected when it starts."),
                    Tick("FPS counter", "show_fps", "Shows the frame rate while you play."),
                    Tick("Skip intro movies", "skip_intro", "Straight to the title screen at startup."),
                    Tick("Achievement pop-ups", "achievement_popups", "Shows a pop-up when you unlock an achievement."),
                    Tick("Back up saves at start", "save_backups", "Each start copies the saves and achievements; the last 10 are kept."),
                };
            } });
            all.push_back({ "display", "Display", "Window, resolution, ultrawide and field of view.", [this] {
                return std::vector<Row>{
                    Tick("Fullscreen", "fullscreen", "Fills the screen. F11 does the same in the game."),
                    List("Resolution", { "720p (original)", "1440p", "2160p (4K)" }, [this] { return std::clamp(get("resolution_scale"), 1, 3) - 1; },
                               [this](int v) { set("resolution_scale", v + 1); }, Next("The game renders at this resolution.")),
                    Tick("Ultrawide", "widescreen", "Fills 21:9 and 32:9 screens with a wider view."),
                    Tick("HUD in the middle", "widescreen_hud", "Keeps the HUD 16:9 in the middle of an ultrawide screen."),
                    Bar("Field of view", "fov", 60, 130, "\xC2\xB0", "90 is the game's own. Above it you may see objects pop in at the edges."),
                    Tick("V-Sync", "vsync", "No tearing. Turn it off for G-Sync / FreeSync."),
                };
            } });
            all.push_back({ "graphics", "Graphics", "Anti-aliasing, scaling and the look of the picture.", [this] {
                return std::vector<Row>{
                    Choice("Anti-aliasing", "antialiasing", { "Off", "FXAA", "FXAA (extreme)", "SMAA (sharper)" }, "Smooths jagged edges. SMAA keeps the picture sharpest."),
                    Choice("Scaling", "filter", { "Bilinear", "AMD CAS (sharpen)", "AMD FSR (upscale)", "NVIDIA NIS (upscale)" }, "How the image is scaled to the window or screen."),
                    Bar("NIS sharpness", "sharpness", 0, 100, "%", "How much NVIDIA NIS sharpens. Only used with that scaling."),
                    Bar("Brightness", "brightness", -50, 50, "", "0 is the game's own."),
                    Bar("Contrast", "contrast", 50, 150, "%", "100% is the game's own."),
                    Bar("Gamma", "gamma", 50, 200, "%", "100% is the game's own."),
                    Bar("Colour", "saturation", 0, 200, "%", "100% is the game's own. 0% is black and white."),
                    Tick("16x texture filtering", "anisotropic_filtering", "Sharper floors and walls seen at an angle."),
                };
            } });
            all.push_back({ "filters", "Filters", "The game's own effects. 100% is how it was made.", [this] {
                static const int kLooks[] = { 0, 1, 2, 3, 5, 9 };
                return std::vector<Row>{
                    Bar("Bloom", "bloom", 0, 200, "%", "The glow round bright things."),
                    Bar("Depth of field", "dof_strength", 0, 200, "%", "How blurred things far away or very near are. 0% is a little faster."),
                    Bar("Colour filter", "colour_filter", 0, 200, "%", "The tint and contrast each level puts on the picture. 0% shows plain colours."),
                    Bar("Fog", "fog", 0, 200, "%", "Lower puts the fog further away, higher brings it closer. 0% has none."),
                    Bar("Outlines", "outlines", 0, 200, "%", "The dark line round characters."),
                    Bar("Camera shake", "shake_strength", 0, 200, "%", "How much hits shake the camera."),
                    List("Screen filter", { "Off", "Film Grit (film grain)", "Cold Front (red kept)", "Comic Ink", "Arcade (CRT)", "Vivid (rich colour)" },
                               [this] {
                                   for (int i = 0; i < 6; i++)
                                       if (kLooks[i] == get("screen_filter"))
                                           return i;
                                   return 0;
                               },
                               [this](int v) { set("screen_filter", kLooks[std::clamp(v, 0, 5)]); }, "An extra look laid over the picture, not one of the game's own."),
                    Bar("Filter strength", "screen_filter_strength", 0, 200, "%", "How strong the screen filter is."),
                };
            } });
            all.push_back({ "performance", "Performance", "Frame rate, videos and shader loading.", [this] {
                static const int kRates[] = { 30, 40, 60, 120, 144, 165, 240, 360, 0 };
                auto index = [this] {
                    for (int i = 0; i < 9 && !customFps; i++)
                        if (kRates[i] == get("fps"))
                            return i;
                    return 9;
                };
                std::vector<Row> rows;
                rows.push_back(List("Frame rate", { "30 (original)", "40 (handheld)", "60", "120", "144", "165", "240", "360", "Match monitor", "Custom" }, index,
                                          [this](int v) {
                                              customFps = v == 9;
                                              if (v < 9)
                                                  set("fps", kRates[v]);
                                          },
                                          "30 is the game's own. Above it, keep the high frame rate fix on."));
                if (index() == 9)
                    rows.push_back(Slide("Custom rate", 30, 360, " FPS", [this] { return std::clamp(get("fps"), 30, 360); }, [this](int v) { set("fps", v); }, "Any rate from 30 to 360."));
                rows.push_back(Tick("High frame rate fix", "high_fps_fix", "Enemies and movement keep their normal speed above 30 FPS."));
                rows.push_back(Tick("Videos at 30 FPS", "video_mode", "Avoids flicker in the game's videos."));
                rows.push_back(Tick("Shader cache", "shader_cache", "Less stutter after the first time."));
                rows.push_back(Tick("Don't wait for shaders", "async_shaders", "Less stutter; an object may appear a moment late instead."));
                rows.push_back(Tick("Build shaders first", "shader_preload", "Slower to start, smoother to play."));
                rows.push_back(Tick("Fast memory tracking", "fast_memory_tracking", "A little less work for the processor. Off is safer: textures or models may glitch."));
                return rows;
            } });
            all.push_back({ "controls", "Controls", "Controller, mouse and keyboard.", [this] {
                return std::vector<Row>{
                    Tick("Vibration", "vibration", "Controller rumble."),
                    Tick("Mouse aim", "mouse_aim", "Play with WASD and the mouse: the mouse turns the camera."),
                    Bar("Mouse sensitivity", "mouse_sensitivity", 1, 200, "", "How far the camera turns when the mouse moves."),
                    Tick("Invert mouse Y", "mouse_invert_y", "Moving the mouse up looks down."),
                    Button("Key bindings", "Change", keyBindings, "Which key or mouse button does what."),
                };
            } });
            all.push_back({ "cheats", "Cheats", "The game's own cheats, without unlocking them first.", [this] {
                return std::vector<Row>{
                    Tick("Master all moves", "cheat_all_moves", "Every combo is learned and mastered."),
                    Tick("Free armour power", "cheat_armor_power", "Armour powers cost no rage."),
                    Tick("Song of Death always on", "cheat_song_of_death", "The Song of Death never runs out."),
                    Tick("Invulnerable", "cheat_invulnerable", "Conan takes no damage, from the next level or checkpoint."),
                };
            } });
            return all;
        }
    };
}
