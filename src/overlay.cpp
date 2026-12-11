// SPDX-License-Identifier: GPL-3.0-or-later
// D5: the wash screen and the keys menu in quads (see overlay.h).

#include "overlay.h"

#include <algorithm>
#include <cmath>

#include "lang.h"
#include "wash_rig.h"

namespace overlay {
namespace {

// 0xAABBGGRR
constexpr uint32_t kText = 0xFFF0F0F0, kBox = 0xC8101010, kKeyText = 0xFF40D0FF, kDim = 0xFFB0B0B0,
                   kSelected = 0xF0804A20, kTitle = 0xFFFFD890;
// D11r (the user 20/11): the prompt in the Mod Hub notice's palette (Brake Fade src/notice_draw.cpp): its panel
// #3B3B3B at 0xD9, no outline, the amber bar under it, its text colour; the keycap a light veil on the panel.
constexpr uint32_t kPromptPanel = 0xD93B3B3B, kPromptText = 0xFFF4F4F4, kKeyTop = 0x1FFFFFFF,
                   kAmber = 0xFF04C2FF;
constexpr uint32_t kWashScreen = 0xFF343434, kWashTruck = 0xFF7B7B7B,
                   kWashMist = 0xFFD7DADD, kWashClock = 0xFFCDD0D2, kWashTrack = 0xFF595C60,
                   kWashProgress = kAmber;

uint32_t WithAlpha(uint32_t rgba, float a) {
    const float k = std::min(std::max(a, 0.f), 1.f);
    const uint32_t alpha = static_cast<uint32_t>(std::lround((rgba >> 24) * k));
    return (rgba & 0x00FFFFFFu) | (alpha << 24);
}

std::vector<char32_t> Codepoints(const std::string& utf8) {
    std::vector<char32_t> out;
    if (lang::DecodeUtf8(utf8, &out)) return out;
    out.clear();
    for (const unsigned char c : utf8) out.push_back(c);  // not UTF-8: Latin-1
    return out;
}

class Painter {
public:
    Painter(Font& f, std::vector<panel::Quad>* out) : font_(f), out_(out) { f.Solid(&su_, &sv_); }

    void Rect(float x0, float y0, float x1, float y1, uint32_t rgba) {
        if ((rgba >> 24) == 0 || x1 <= x0 || y1 <= y0) return;
        out_->push_back({x0, y0, x1, y1, su_, sv_, su_, sv_, rgba});
    }

    // One line from (x, y) = its top-left; returns its width.
    int Text(float x, float y, const std::string& utf8, uint32_t rgba, float scale = 1.f) {
        if ((rgba >> 24) == 0) return 0;
        const float x_start = x;
        x = std::round(x), y = std::round(y);
        for (const char32_t c : Codepoints(utf8)) {
            Glyph g;
            if (!font_.GetScaled(c, scale, &g) && !font_.GetScaled(U'?', scale, &g)) continue;
            const float k = g.scale;
            if (g.w > 0 && g.h > 0)
                out_->push_back({x + g.x * k, y + g.y * k, x + (g.x + g.w) * k, y + (g.y + g.h) * k,
                                 g.u0, g.v0, g.u1, g.v1, rgba});
            x += g.advance * k;
        }
        return static_cast<int>(x - std::round(x_start));
    }

    float Width(const std::string& utf8, float scale = 1.f) { return TextWidth(font_, utf8, scale); }

    // D11c: a box with rounded corners (radius r), in one-pixel rows at the corners. D11l (N45, the user 30/10: "more
    // quality"): each corner row
    // ends in a partly covered pixel (its exact edge), and the corner's outermost rows by how much of them the arc holds.
    // round_top / round_bottom = false: those two corners square (the Mod Hub notice: a panel rounded on top, its bar below).
    void RoundRect(float x0, float y0, float x1, float y1, float r, uint32_t rgba, bool round_top = true, bool round_bottom = true) {
        r = std::min(r, std::min(x1 - x0, y1 - y0) / 2);
        if (r < 1) return Rect(x0, y0, x1, y1, rgba);
        const int rows = int(std::ceil(r));
        for (int i = 0; i < rows; ++i) {
            // The arc's width over this row, sampled at four heights in it. D11r (the user 20/11: "two lines across the
            // button"): every row is whole; a fractional radius once left its innermost row at a fraction of the alpha.
            float in = 0.f;
            for (int k = 0; k < 4; ++k) {
                const float dy = r - float(i) - (float(k) + 0.5f) / 4.f;
                const float half = std::sqrt(std::max(0.f, r * r - dy * dy));
                in += (r - half) / 4.f;
            }
            const uint32_t c = rgba;
            if (round_top) Span(x0 + in, x1 - in, y0 + float(i), y0 + float(i) + 1, c);
            else Rect(x0, y0 + float(i), x1, y0 + float(i) + 1, rgba);
            if (round_bottom) Span(x0 + in, x1 - in, y1 - float(i) - 1, y1 - float(i), c);
            else Rect(x0, y1 - float(i) - 1, x1, y1 - float(i), rgba);
        }
        Rect(x0, y0 + float(rows), x1, y1 - float(rows), rgba);
    }
    // D11l: a row from x a to x b, the two end pixels as much as they are covered.
    void Span(float a, float b, float ya, float yb, uint32_t rgba) {
        const float ia = std::ceil(a), ib = std::floor(b);
        if (ib < ia) return Rect(std::floor(a), ya, std::floor(a) + 1, yb, WithAlpha(rgba, b - a));
        Rect(ia, ya, ib, yb, rgba);
        if (ia > a) Rect(ia - 1, ya, ia, yb, WithAlpha(rgba, ia - a));
        if (b > ib) Rect(ib, ya, ib + 1, yb, WithAlpha(rgba, b - ib));
    }
    int Line() const { return font_.LineHeight(); }

private:
    Font& font_;
    std::vector<panel::Quad>* out_;
    float su_ = 0, sv_ = 0;
};

// D11f: the visit's line icon, drawn on a small pixel canvas (the quads are axis-aligned boxes): every stroke keeps
// its coverage per pixel (soft edges, in 4 steps), then each row goes out as runs of the same ink and step, so the
// strokes never overlap (no brighter joins while the screen fades).
class Icon {
public:
    // A canvas of w x h pixels; (ox, oy) = where the icon's (0, 0) falls on it; s = pixels per icon unit.
    Icon(int w, int h, float ox, float oy, float s)
        : w_(w), h_(h), ox_(ox), oy_(oy), s_(s), cover_(size_t(w) * size_t(h), 0.f), ink_(size_t(w) * size_t(h), 0) {}

    // A polyline in icon units, `width` units wide.
    void Stroke(const std::vector<float>& xy, bool closed, float width, uint8_t ink) {
        const size_t n = xy.size() / 2;
        for (size_t i = 0; i + (closed ? 0 : 1) < n; ++i) {
            const size_t j = (i + 1) % n;
            Segment(xy[2 * i], xy[2 * i + 1], xy[2 * j], xy[2 * j + 1], width, ink);
        }
    }
    // D11i: closed polygons in icon units (x y pairs; polygon k is points start[k] .. start[k + 1] - 1), filled with
    // the non-zero rule: 8 sub-rows per pixel row (D11l; 4 before), each span's ends at their exact x.
    static constexpr int kSubRows = 8;
    void Fill(const float* pts, const int* start, int polys, uint8_t ink) {
        std::vector<float> acc(cover_.size(), 0.f);
        struct Cross {
            float x;
            int dir;
        };
        std::vector<Cross> xs;
        for (int r = 0; r < h_; ++r)
            for (int sub = 0; sub < kSubRows; ++sub) {
                const float sy = float(r) + (float(sub) + 0.5f) / float(kSubRows);
                xs.clear();
                for (int k = 0; k < polys; ++k)
                    for (int i = start[k]; i < start[k + 1]; ++i) {
                        const int j = i + 1 < start[k + 1] ? i + 1 : start[k];
                        const float ay = oy_ + pts[2 * i + 1] * s_, by = oy_ + pts[2 * j + 1] * s_;
                        if ((ay <= sy) == (by <= sy)) continue;
                        const float ax = ox_ + pts[2 * i] * s_, bx = ox_ + pts[2 * j] * s_;
                        xs.push_back({ax + (sy - ay) / (by - ay) * (bx - ax), by > ay ? 1 : -1});
                    }
                std::sort(xs.begin(), xs.end(), [](const Cross& a, const Cross& b) { return a.x < b.x; });
                int wind = 0;
                for (size_t q = 0; q + 1 < xs.size(); ++q) {
                    wind += xs[q].dir;
                    if (wind != 0) Span(&acc, r, xs[q].x, xs[q + 1].x);
                }
            }
        for (size_t i = 0; i < acc.size(); ++i) {
            const float cov = std::min(acc[i], 1.f);
            if (cov > cover_[i]) cover_[i] = cov, ink_[i] = ink;
        }
    }
    // D11q (the user 20/11, 4K: the animation "very poor quality"): a small coverage image (sw x sh, 0..1) magnified
    // onto the canvas: read between its pixels (bilinear), then its edge made one screen pixel wide again (the 50%
    // contour, soft over a pixel), so the outline is smooth instead of blocks of s x s pixels.
    void Magnify(const std::vector<float>& src, int sw, int sh, uint8_t ink) {
        auto at = [&](int x, int y) {
            return x < 0 || y < 0 || x >= sw || y >= sh ? 0.f : src[size_t(y) * size_t(sw) + size_t(x)];
        };
        for (int r = 0; r < h_; ++r)
            for (int c = 0; c < w_; ++c) {
                const float fx = (float(c) + 0.5f) / s_ - 0.5f, fy = (float(r) + 0.5f) / s_ - 0.5f;
                const int x0 = int(std::floor(fx)), y0 = int(std::floor(fy));
                const float tx = fx - float(x0), ty = fy - float(y0);
                const float a = (at(x0, y0) * (1 - tx) + at(x0 + 1, y0) * tx) * (1 - ty) +
                                (at(x0, y0 + 1) * (1 - tx) + at(x0 + 1, y0 + 1) * tx) * ty;
                const float cov = std::clamp((a - 0.5f) * std::max(s_, 1.f) + 0.5f, 0.f, 1.f);
                const size_t i = size_t(r) * size_t(w_) + size_t(c);
                if (cov > cover_[i]) cover_[i] = cov, ink_[i] = ink;
            }
    }
    // The canvas in quads at (x, y) on the screen; inks[k] = the colour of ink k (its alpha as wanted).
    void Emit(Painter& p, float x, float y, const uint32_t* inks) const {
        x = std::round(x), y = std::round(y);  // whole pixels: each canvas pixel lands on one screen pixel
        for (int r = 0; r < h_; ++r) {
            int c = 0;
            while (c < w_) {
                const size_t i = size_t(r) * size_t(w_) + size_t(c);
                const int level = Level(i);
                if (level == 0) {
                    ++c;
                    continue;
                }
                int e = c + 1;
                while (e < w_ && ink_[i + size_t(e - c)] == ink_[i] && Level(i + size_t(e - c)) == level) ++e;
                p.Rect(x + float(c), y + float(r), x + float(e), y + float(r + 1),
                       WithAlpha(inks[ink_[i]], float(level) / float(kLevels)));
                c = e;
            }
        }
    }

private:
    // A sub-row's span from x0 to x1 into `acc`, by how much of each pixel it covers.
    void Span(std::vector<float>* acc, int r, float x0, float x1) const {
        x0 = std::max(x0, 0.f), x1 = std::min(x1, float(w_));
        if (x1 <= x0) return;
        float* row = acc->data() + size_t(r) * size_t(w_);
        const int c0 = int(x0), c1 = std::min(int(x1), w_ - 1);
        const float k = 1.f / float(kSubRows);
        if (c0 == c1) {
            row[c0] += (x1 - x0) * k;
            return;
        }
        row[c0] += (float(c0 + 1) - x0) * k;
        for (int c = c0 + 1; c < c1; ++c) row[c] += k;
        row[c1] += (x1 - float(c1)) * k;
    }
    // D11l: 16 steps of coverage (4 before: the user saw the icon "with little resolution").
    static constexpr int kLevels = 16;
    int Level(size_t i) const { return ink_[i] == 0 ? 0 : static_cast<int>(std::lround(cover_[i] * float(kLevels))); }

    void Segment(float ax, float ay, float bx, float by, float width, uint8_t ink) {
        ax = ox_ + ax * s_, ay = oy_ + ay * s_, bx = ox_ + bx * s_, by = oy_ + by * s_;
        const float half = width * s_ / 2, dx = bx - ax, dy = by - ay, len2 = dx * dx + dy * dy;
        Cover(std::min(ax, bx) - half, std::min(ay, by) - half, std::max(ax, bx) + half, std::max(ay, by) + half, ink,
              [&](float px, float py) {
                  const float t = len2 > 0 ? std::min(std::max(((px - ax) * dx + (py - ay) * dy) / len2, 0.f), 1.f) : 0.f;
                  return std::hypot(px - (ax + t * dx), py - (ay + t * dy)) - half;
              });
    }
    // Each pixel of the box: `outside`(its centre) = how far out of the shape, in pixels.
    template <class F>
    void Cover(float x0, float y0, float x1, float y1, uint8_t ink, F outside) {
        const int c0 = std::max(0, int(std::floor(x0 - 1))), c1 = std::min(w_ - 1, int(std::ceil(x1 + 1)));
        const int r0 = std::max(0, int(std::floor(y0 - 1))), r1 = std::min(h_ - 1, int(std::ceil(y1 + 1)));
        for (int r = r0; r <= r1; ++r)
            for (int c = c0; c <= c1; ++c) {
                const float cov = std::min(std::max(0.5f - outside(float(c) + 0.5f, float(r) + 0.5f), 0.f), 1.f);
                const size_t i = size_t(r) * size_t(w_) + size_t(c);
                if (cov > cover_[i]) cover_[i] = cov, ink_[i] = ink;
            }
    }

    int w_, h_;
    float ox_, oy_, s_;
    std::vector<float> cover_;
    std::vector<uint8_t> ink_;
};

// The visit uses the rig from the cargo loading screen.
void LayoutVisit(const Wash& w, Painter& p, float W, float H, float line) {
    const float s = std::min({W / 345.f, H / 680.f, 2.6f});
    const float a = w.darkness;
    const float show = std::clamp(w.show, 0.f, 1.f);
    const float left = std::round(W / 2 - 93 * s);
    const float top = std::round(H * 0.48f - (106 * s + 2 * line) / 2);
    const uint32_t inks[] = {0, WithAlpha(kWashClock, a), WithAlpha(kAmber, a)};
    {
        constexpr int kRigW = 134, kRigH = 43;  // wash_rig::spans' extent
        std::vector<float> rig(size_t(kRigW) * kRigH, 0.f);
        for (const auto& span : wash_rig::spans)
            for (int x = span.x0; x < span.x1; ++x) rig[size_t(span.y) * kRigW + size_t(x)] = span.alpha / 255.f;
        Icon body(int(std::ceil(kRigW * s)), int(std::ceil(kRigH * s)), 0, 0, s);
        body.Magnify(rig, kRigW, kRigH, 1);
        const uint32_t truck[] = {0, WithAlpha(kWashTruck, a)};
        body.Emit(p, left, top + 31 * s, truck);
    }

    for (int i = 0; i < 3; ++i) {
        const float t = w.motion * 0.85f + i / 3.f;
        const float fall = t - std::floor(t);
        const float x = left + (23 + 24 * i) * s;
        const float y = top + 24 * fall * fall * s;
        const float drop[] = {3,0, 5.5f,4, 6,6, 5,8, 3,9, 1,8, 0,6, 0.5f,4};
        constexpr int ends[] = {0,8};
        Icon water(int(std::ceil(7*s)), int(std::ceil(10*s)), 0, 0, s);
        water.Fill(drop, ends, 1, 1);
        const uint32_t mist[] = {0, WithAlpha(kWashMist, a * std::min({1.f, fall * 6, (1 - fall) * 6}))};
        water.Emit(p, x, y, mist);
    }

    Icon clock(int(std::ceil(36*s)), int(std::ceil(36*s)), 0, 0, s);
    std::vector<float> rim;
    constexpr float turn = 6.2831853f;
    for (int i = 0; i < 32; ++i) {
        rim.push_back(18 + 15 * std::cos(turn * i / 32));
        rim.push_back(18 + 15 * std::sin(turn * i / 32));
    }
    clock.Stroke(rim, true, 2.4f, 1);
    auto hand = [&](float angle, float length) {
        clock.Stroke({18,18, 18 + length * std::sin(angle),18 - length * std::cos(angle)}, false, 2.4f, 2);
    };
    hand(turn * (w.clock_minute % 720) / 720, 7);
    hand(turn * (w.clock_minute % 60) / 60, 11);
    clock.Emit(p, left + 150*s, top + 35*s, inks);

    const float y = top + 99 * s;
    const float scale = 1.35f;
    const std::string status = w.washing_text + (w.washing_detail.empty() ? "" : " ");
    const float status_w = p.Width(status, scale);
    const float x = std::round((W - status_w - p.Width(w.washing_detail, scale)) / 2);
    p.Text(x, std::round(y), status, WithAlpha(kText, a), scale);
    p.Text(x + status_w, std::round(y), w.washing_detail, WithAlpha(kAmber, a), scale);
    const float bar_x = std::round(W / 2 - 146 * s), bar_w = std::round(292 * s);
    const float bar_y = std::round(y + 1.85f * line), bar_h = std::max(2.f, std::round(3 * s));
    p.Rect(bar_x, bar_y, bar_x + bar_w, bar_y + bar_h, WithAlpha(kWashTrack, a));
    p.Rect(bar_x, bar_y, bar_x + std::round(show * bar_w), bar_y + bar_h, WithAlpha(kWashProgress, a));
}

void LayoutWash(const Wash& w, Painter& p, int width, int height) {
    const float W = float(width), H = float(height), line = float(p.Line());
    if (w.darkness > 0.f) p.Rect(0, 0, W, H, WithAlpha(kWashScreen, w.darkness));
    if (w.washing && w.darkness > 0.f) LayoutVisit(w, p, W, H, line);
    if (!w.message.empty()) {
        const bool keyed = !w.key.empty(), priced = !w.detail.empty();
        const float text_scale = 23.f / line, key_scale = 20.f / line;
        const float key_text_w = p.Width(w.key) * key_scale;
        const float key_w = keyed ? std::max(98.f, key_text_w + 22.f) : 0.f;
        const float text_w = p.Width(w.message) * text_scale;
        const float price_w = p.Width(w.detail) * text_scale;
        const float base_w = 44 + key_w + (keyed ? 17.f : 0.f) + text_w + (priced ? 35.f + price_w : 0.f);
        const float u = std::min(std::clamp(H / 1080.f, .68f, 1.45f), W * .93f / base_w);
        // D11q: the texts measured again at the size they are drawn (each size rendered by the font, never magnified).
        const float key_tw = p.Width(w.key, key_scale * u), text_tw = p.Width(w.message, text_scale * u);
        const float price_tw = priced ? p.Width(w.detail, text_scale * u) : 0.f;
        const float box_w = std::round(base_w * u + std::max(0.f, text_tw - text_w * u) + std::max(0.f, price_tw - price_w * u));
        const float box_h = std::round(54 * u);
        const float bx = std::round((W - box_w) / 2), by = std::round(H * std::clamp(w.y, .2f, .98f) - box_h);
        const float bar = std::max(2.f, std::round(4 * u)), panel_h = box_h - bar;
        const float mid = by + panel_h / 2, radius = 5 * u;
        p.RoundRect(bx, by, bx + box_w, by + panel_h, radius, kPromptPanel, true, false);
        p.RoundRect(bx, by + panel_h, bx + box_w, by + box_h, std::min(radius, bar), kAmber, false, true);
        float x = bx + 19 * u;
        if (keyed) {
            const float ky = mid - 16 * u, kw = key_w * u;
            p.RoundRect(x, ky, x + kw, ky + 32 * u, 4 * u, kKeyTop);
            p.Text(x + (kw - key_tw) / 2, mid - 10 * u, w.key, kAmber, key_scale * u);
            x += kw + 17 * u;
        }
        const float ty = mid - 11.5f * u;
        p.Text(x, ty, w.message, kPromptText, text_scale * u);
        if (priced) {
            p.Text(x + text_tw + 35 * u, ty, w.detail, kAmber, text_scale * u);
        }
    }
}

void LayoutMenu(const Menu& m, Painter& p, int width, int height) {
    const float line = float(p.Line()), pad = std::round(line * 0.8f), gap = std::round(line * 1.5f);
    float label_w = 0, value_w = 0, extra_w = float(p.Width(m.title));
    for (const MenuRow& r : m.rows) {
        label_w = std::max(label_w, float(p.Width(r.label)));
        value_w = std::max(value_w, float(p.Width(r.value)));
    }
    for (const std::string& h : m.help) extra_w = std::max(extra_w, float(p.Width(h)));
    extra_w = std::max(extra_w, float(p.Width(m.status)));
    const float inner = std::max(label_w + gap + value_w, extra_w);
    const float row_h = std::round(line * 1.3f);
    const float box_w = inner + 2 * pad;
    const float box_h = pad + row_h * 1.5f + row_h * float(m.rows.size()) + row_h * 0.5f +
                        (m.status.empty() ? 0.f : row_h) + line * float(m.help.size()) + pad;
    const float x0 = std::round((float(width) - box_w) / 2), y0 = std::round((float(height) - box_h) / 2.5f);
    p.Rect(x0, y0, x0 + box_w, y0 + box_h, kBox);
    float y = y0 + pad;
    p.Text(x0 + pad, y, m.title, kTitle);
    y += row_h * 1.5f;
    for (const MenuRow& r : m.rows) {
        if (r.selected) p.Rect(x0 + pad / 2, y - (row_h - line) / 2, x0 + box_w - pad / 2, y + line + (row_h - line) / 2, kSelected);
        p.Text(x0 + pad, y, r.label, r.selected ? kText : kDim);
        const float vw = float(p.Width(r.value));
        p.Text(x0 + box_w - pad - vw, y, r.value, r.editing ? kTitle : kKeyText);
        y += row_h;
    }
    y += row_h * 0.5f;
    if (!m.status.empty()) {
        p.Text(x0 + pad, y, m.status, kTitle);
        y += row_h;
    }
    for (const std::string& h : m.help) {
        p.Text(x0 + pad, y, h, kDim);
        y += line;
    }
}

}  // namespace

// D11f (the user, 29/10: the prompt "too big"): ~21 px at 1080p (was 28). D11g (30/10: "still too big, half the
// size"): 14 px at 1440p (the user's 3440x1440; was 27). D11h (30/10: "the size must follow each player's screen, as
// the game's own notice"): the game's notice is ~14 px at 1440p (measured in the user's print), so the same share of
// the height on every screen (11 px at 1080p, 21 at 4K); the floor only for tiny windows.
int FontPx(int screen_h) { return std::max(9, static_cast<int>(std::lround(screen_h * 14.0 / 1440.0))); }

float TextWidth(Font& f, const std::string& utf8, float scale) {
    float w = 0;
    for (const char32_t c : Codepoints(utf8)) {
        Glyph g;
        if (f.GetScaled(c, scale, &g) || f.GetScaled(U'?', scale, &g)) w += g.advance * g.scale;
    }
    return w;
}

std::vector<panel::Quad> Layout(const View& v, Font& f, int width, int height) {
    std::vector<panel::Quad> out;
    if (width <= 0 || height <= 0) return out;
    Painter p(f, &out);
    LayoutWash(v.wash, p, width, height);
    if (v.menu.open) LayoutMenu(v.menu, p, width, height);
    return out;
}

}  // namespace overlay
