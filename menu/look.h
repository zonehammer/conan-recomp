// Conan's look, "Bronze and blood": forged bronze frames, dark leather, a rune-cut sword.
// Included by menu.h. All positions are in the page's 1920 x 1080 units.
#pragma once

namespace menu::look
{
    constexpr Col kInk = 0xFFE3D4B6, kDim = 0xFF9C8A6C, kHot = 0xFFFFF3D8, kValue = 0xFFF0CF94, kOffLit = 0xFFD8C4A0, kHelp = 0xFFDCC9A3,
                  kArrow = 0xFF7D6240, kArrowLit = 0xFFFFD48A, kBronze = 0xFFC99552;
    constexpr float kPad = 16;   // the panel's rows keep this far from its frame

    struct Button { float x, y, w, h; std::string text, help; };
    struct Geo
    {
        float x, y, w, h;                       // F1: the window
        float cx, ty, k, sword, sy;             // the title and the sword under it
        float tabX, tabY, tabP, tabW;
        float px, py, pw, ph, rh, L, R, vL, rowZ;   // the panel, its rows; names from L, values from vL to R
        float helpX, helpY, helpZ, helpW;
        float footZ, lineY, closeX, closeY;
        std::vector<Button> foot;
    };

    inline Geo Geometry(bool inGame)
    {
        const std::string handheld = "720p with AMD FSR, FXAA, 40 FPS and V-Sync: for handheld PCs.";
        if (inGame)
            return { 250, 112, 1420, 858, 960, 176, 0.80f, 0.72f, 240, 292, 334, 67, 340,
                     650, 300, 976, 476, 56, 708, 1568, 1138, 27, 1138, 818, 25, 960, 22, 866, 1614, 164,
                     { { 290, 914, 198, 48, "Reset to defaults", "Puts the options back to how they came." },
                       { 500, 914, 198, 48, "Handheld preset", handheld },
                       { 710, 914, 198, 48, "Quit to desktop", "Progress since the last checkpoint is lost." } } };
        return { 0, 0, 1920, 1080, 900, 74, 1.06f, 0.87f, 150, 84, 312, 80, 400,
                 500, 262, 800, 592, 66, 558, 1242, 900, 31, 900, 906, 27, 1060, 27, 948, -100, -100,
                 { { 74, 1010, 250, 58, "Handheld preset", handheld }, { 1516, 1010, 330, 96, "Play", "Saves the settings and starts the game." } } };
    }

    inline void Mid(Canvas& c, const char* p, float cx, float cy, float k = 1, Col tint = 0xFFFFFFFF)
    {
        float w, h;
        if (c.Size(p, w, h))
            c.Picture(p, cx - w * k * 0.5f, cy - h * k * 0.5f, w * k, h * k, tint);
    }
    inline void Letters(Canvas& c, Font f, float z, float x, float y, const std::string& t, Col col, Align a = Align::Left)
    {
        c.Text(f, z, x + 1, y + 2, t, 0xC8000000, a);
        c.Text(f, z, x, y, t, col, a);
    }
    // Cut in nine: the corners keep their shape, the rest stretches. corner: in the picture's own units.
    inline void Nine(Canvas& c, const char* p, float x, float y, float w, float h, float corner, Col tint = 0xFFFFFFFF, float k = 1)
    {
        float pw, ph;
        if (!c.Size(p, pw, ph))
            return;
        const float cw = std::min(corner * k, w * 0.5f), ch = std::min(corner * k, h * 0.5f);
        const float X[4] = { x, x + cw, x + w - cw, x + w }, Y[4] = { y, y + ch, y + h - ch, y + h };
        const float U[4] = { 0, corner / pw, 1 - corner / pw, 1 }, V[4] = { 0, corner / ph, 1 - corner / ph, 1 };
        for (int j = 0; j < 3; j++)
            for (int i = 0; i < 3; i++)
                if (X[i + 1] > X[i] && Y[j + 1] > Y[j])
                    c.Picture(p, X[i], Y[j], X[i + 1] - X[i], Y[j + 1] - Y[j], tint, U[i], V[j], U[i + 1], V[j + 1]);
    }
    inline void Shade(Canvas& c, float x, float y, float w, float h, float alpha) { Nine(c, "shade", x - 32, y - 32, w + 64, h + 64, 60, Alpha(0, alpha)); }
    inline void Rule(Canvas& c, float x, float y, float w, float a) { c.Picture("line", x, y, w, 1.5f, Alpha(kBronze, a)); }
    inline void Frame(Canvas& c, float x, float y, float w, float h, bool big)
    {
        const float o = big ? 39.0f : 26.0f;
        Nine(c, big ? "frame" : "frame-s", x - o, y - o, w + 2 * o, h + 2 * o, big ? 236.0f : 146.0f);
    }

    inline void Backdrop(Canvas& c, const Geo& g, bool inGame)
    {
        if (!inGame)
        {
            c.Picture("back", 0, 0, 1920, 1080);
            return;
        }
        c.Rect(-4000, -4000, 10000, 10000, 0x60000000, 0x60000000);   // the game behind it, darkened
        Shade(c, g.x - 20, g.y - 10, g.w + 40, g.h + 50, 0.9f);
        c.Picture("leather", g.x, g.y, g.w, g.h);
        c.Rect(g.x, g.y, g.w, g.h, 0x7A090604, 0x7A090604);
        Frame(c, g.x, g.y, g.w, g.h, true);
    }
    inline void Heading(Canvas& c, const Geo& g, bool inGame, const std::string& id, const std::string& name, const std::string& version)
    {
        c.Picture("glow", g.cx - 520, g.ty - 90, 1040, 190, 0x707A2014);
        Mid(c, "sword", g.cx + (inGame ? 6.0f : 0.0f) + 2, g.sy + 8, g.sword, 0x90000000);
        Mid(c, "sword", g.cx + (inGame ? 6.0f : 0.0f), g.sy, g.sword);
        float w, h;
        if (c.Size(("t-" + id).c_str(), w, h))
            Mid(c, ("t-" + id).c_str(), g.cx, g.ty, g.k);
        else
            Letters(c, Font::Head, 62 * g.k, g.cx, g.ty, name, kValue, Align::Centre);
        if (c.Size("logo", w, h))
            c.Picture("logo", inGame ? 288.0f : 58.0f, inGame ? 136.0f : 22.0f, w * (inGame ? 0.60f : 0.94f), h * (inGame ? 0.60f : 0.94f));
        Letters(c, Font::Body, inGame ? 20.0f : 25.0f, inGame ? 306.0f : 84.0f, inGame ? 206.0f : 124.0f, "Recompiled for PC", kDim);
        Letters(c, Font::Body, inGame ? 21.0f : 24.0f, inGame ? 1578.0f : 1846.0f, inGame ? 166.0f : 64.0f, version, kDim, Align::Right);
        if (inGame)
            Letters(c, Font::Body, 34, g.closeX, g.closeY, "\xC3\x97", 0xFFDBA964, Align::Centre);
    }
    inline void Tab(Canvas& c, const Geo& g, bool inGame, float y, const std::string& name, bool on, bool hot)
    {
        if (on)
        {
            const float x = inGame ? g.x + 8 : 0, h = inGame ? 58.0f : 68.0f;
            c.Picture("band", x, y - h * 0.5f, inGame ? 392.0f : 480.0f, h, hot ? 0xFFFFFFFF : 0xFFD8D0CC);
            c.Picture("glow", x - 30, y - h, 70, h * 2, 0x60FF9C4A);
            c.Rect(x, y - h * 0.5f, 5, h, 0xFFFFE7B0, 0xFFB67A38);
        }
        Letters(c, Font::Head, inGame ? 28.0f : 35.0f, g.tabX, y, name, on ? kHot : hot ? kValue : 0xFFC9B692);
    }
    inline void Panel(Canvas& c, const Geo& g, bool inGame)
    {
        if (inGame)
            c.Rect(g.px, g.py, g.pw, g.ph, 0xB0050302, 0xB0050302);
        else
        {
            Shade(c, g.px, g.py + 14, g.pw, g.ph, 0.75f);
            c.Picture("leather", g.px, g.py, g.pw, g.ph, 0xF2FFFFFF);
            c.Rect(g.px, g.py, g.pw, g.ph, 0xC4060403, 0xC4060403);
        }
        Frame(c, g.px, g.py, g.pw, g.ph, false);
    }
    inline void Between(Canvas& c, const Geo& g, float y) { Rule(c, g.L - 10, y - 0.75f, g.R - g.L + 20, 0.20f); }
    inline void LitIn(Canvas& c, float x, float y, float w, float h) { c.Picture("row", x, y, w, h); }
    inline void Lit(Canvas& c, const Geo& g, float y, float h) { LitIn(c, g.px + 22, y + 2, g.pw - 44, h - 4); }

    // The slider: a blade drawn out of its hilt.
    inline float SliderWide(const Geo& g) { return g.R - g.vL - 92; }
    inline float SliderAt(const Geo& g, float x) { return std::clamp((x - g.vL) / SliderWide(g), 0.0f, 1.0f); }
    inline void Slider(Canvas& c, const Geo& g, float y, float f)
    {
        constexpr float k = 0.86f;
        const float w = SliderWide(g), bw = std::max(34.0f, w * f);
        Nine(c, "groove", g.vL - 1.5f, y - 8.5f, w + 3, 17, 8.5f);
        float pw, ph;
        if (c.Size("slide-blade", pw, ph))
            c.Picture("slide-blade", g.vL, y - ph * k * 0.5f, bw, ph * k, 0xFFFFFFFF, std::max(0.0f, 1 - bw / (pw * k)), 0, 1, 1);
        if (c.Size("slide-hilt", pw, ph))
            c.Picture("slide-hilt", g.vL - 24 * k, y - ph * k * 0.5f, 36 * k, ph * k, 0xFFFFFFFF, 32 / pw, 0, 68 / pw, 1);
    }
    inline void SmallButton(Canvas& c, float cx, float y, float h, float z, const std::string& t, bool lit)
    {
        const float w = std::max(190.0f, c.Width(Font::Body, z, t) + 44);
        Nine(c, lit ? "btn-s-lit" : "btn-s", cx - w * 0.5f, y - h * 0.5f, w, h, 20);
        Letters(c, Font::Body, z, cx, y, t, lit ? kHot : kInk, Align::Centre);
    }
    inline void BigButton(Canvas& c, float x, float y, float w, float h, float z, const std::string& t, bool lit)
    {
        Nine(c, lit ? "btn-lit" : "btn", x, y - h * 0.5f, w, h, 24);
        Letters(c, Font::Body, z, x + w * 0.5f, y + 1, t, lit ? kHot : kInk, Align::Centre);
    }
    inline void Play(Canvas& c, const Button& b, bool lit, bool can)
    {
        if (lit && can)
            c.Picture("glow", b.x - 90, b.y - 110, b.w + 180, 220, 0xB0FF6A30);
        const Col tint = can ? 0xFFFFFFFF : 0xFF605850;
        c.Picture("play", b.x, b.y - 48, 330, 96, tint);
        Mid(c, "t-play", b.x + 165, b.y - 3, lit ? 1.08f : 1.02f, tint);
    }
    inline void Popup(Canvas& c, float x, float y, float w, float h)
    {
        Shade(c, x, y + 10, w, h, 0.95f);
        c.Rect(x, y, w, h, 0xFF120C08, 0xFF0A0604);
        Nine(c, "frame-s", x - 14, y - 14, w + 28, h + 28, 146, 0xFFFFFFFF, 0.5f);
    }
    inline void FootLine(Canvas& c, const Geo& g, bool inGame) { inGame ? Rule(c, g.x + 40, g.lineY, g.w - 80, 0.45f) : Rule(c, 40, g.lineY, 1840, 0.55f); }
    inline void Prompts(Canvas& c, const Geo& g, bool pad, bool ps)
    {
        const float y = g.foot[0].y;
        if (!pad)
        {
            Mid(c, "pad-f1", 1494, y);
            Letters(c, Font::Body, 24, 1534, y, "Close", kInk);
            return;
        }
        Mid(c, ps ? "pad-l1" : "pad-lb", 1108, y), Mid(c, ps ? "pad-r1" : "pad-rb", 1172, y);
        Letters(c, Font::Body, 24, 1212, y, "Section", kInk);
        Mid(c, ps ? "pad-cross" : "pad-a", 1332, y);
        Letters(c, Font::Body, 24, 1362, y, "Select", kInk);
        Mid(c, ps ? "pad-circle" : "pad-b", 1474, y);
        Letters(c, Font::Body, 24, 1504, y, "Back", kInk);
    }
}
