/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (BANDSALAT) */
/* Two reels and the tape between them as a tangle: WOW and AGE make the mess, a dropout tears it, the reels turn as unevenly as the sound. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    struct Way { std::vector<juce::Point<float>> p; float ph; }; std::vector<Way> ways; float turn = 0, sp = 100, drop = 0, mess = 0.5f, shown = -1, sway = 0, run = 0; int still = 0;
    Pic() { juce::Random r(9); const auto u = [&r](float a, float b) { return a + (b - a) * r.nextFloat(); }; for (int j = 0; j < 7; j++) { Way w; w.ph = u(0, 6); w.p.push_back({-1.0f + u(-0.03f, 0.05f), u(-0.2f, 0.4f)}); for (int k = 0; k < 9; k++) w.p.push_back({-0.72f + 1.44f * (float)k / 8 + u(-0.28f, 0.28f), u(-1, 1)}); w.p.push_back({1, u(-0.35f, 0.3f)}); ways.push_back(w); } }
    bool advance(const fx::View &v) override
    {
        const float want = v.meter(0) > 1 ? v.meter(0) : 100; sp += (want - sp) * 0.3f; drop += (v.meter(1) - drop) * 0.4f; run += ((v.meter(2) > 0.0005f ? 1.0f : 0.0f) - run) * 0.05f; turn += v.dt * 1.7f * run * sp * 0.01f; sway += v.dt * run * (0.4f + 1.2f * v.value(0));
        mess += ((0.25f + 0.45f * v.value(0) + 0.3f * v.value(4)) - mess) * 0.1f; const float s = run + mess * 3 + drop; still = run < 0.01f && std::abs(s - shown) < 0.001f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        layer([](fx::Canvas &c) { c.g.setGradientFill({c.a.withMultipliedBrightness(0.09f), 0, 0, c.a.withMultipliedBrightness(0.04f), 0, 100, false}); c.g.fillAll(); }, 0);
        layer([this](fx::Canvas &c) {
            const Colour bone = c.a.interpolatedWith(Colour(0xffe8dcc6), 0.72f); int n = 0;
            for (auto q : {juce::Point<float>(0.24f, 37), {0.76f, 25}}) { const float x = c.A * q.x, R = q.y, t0 = turn * (n++ ? 1.45f : 1.0f); juce::ColourGradient g(c.a.withMultipliedBrightness(0.13f), x, 50, c.a.withMultipliedBrightness(0.17f), x + R, 50, true); g.addColour(0.75, c.a.withMultipliedBrightness(0.25f)); c.g.setGradientFill(g); c.g.fillEllipse(x - R, 50 - R, 2 * R, 2 * R);
                for (float r = 13; r < R; r += 1.6f) { c.g.setColour(c.a.withAlpha(0.10f)); c.g.drawEllipse(x - r, 50 - r, 2 * r, 2 * r, 0.25f); } juce::Path gl; for (int k = 0; k < 2; k++) gl.addPieSegment(x - R, 50 - R, 2 * R, 2 * R, t0 + (float)k * fx::PI, t0 + (float)k * fx::PI + 0.35f, 0.36f); c.fill(gl, c.a.withAlpha(0.10f));
                c.dot(x, 50, 12, bone); c.dot(x, 50, 7, Colour(0xff0a0504)); for (int k = 0; k < 6; k++) { const float t = t0 + (float)k * fx::PI / 3; c.line(x + 7.4f * std::cos(t), 50 + 7.4f * std::sin(t), x + 4.6f * std::cos(t), 50 + 4.6f * std::sin(t), 2.1f, bone); } }
        }, 0.12f);
        layer([this](fx::Canvas &c) {
            const float x0 = c.A * 0.24f + 26, x1 = c.A * 0.76f - 18, m = (x0 + x1) / 2, h = (x1 - x0) / 2;
            for (size_t j = 0; j < ways.size(); j++) { if ((float)j > 1 + 6.5f * mess) break; auto &w = ways[j]; std::vector<juce::Point<float>> p; for (size_t k = 0; k < w.p.size(); k++) { const float a = w.ph + (float)k * 1.7f; p.push_back({m + h * w.p[k].x + 2.5f * std::sin(sway + a), 50 + 39 * mess * 1.25f * w.p[k].y + 3 * std::sin(sway * 1.3f + a * 2)}); }
                juce::Point<float> last = p[0]; int i = 0;
                for (size_t k = 0; k + 1 < p.size(); k++) { const auto a = p[k > 0 ? k - 1 : 0], b = p[k], d = p[k + 1], e = p[std::min(k + 2, p.size() - 1)];
                    for (int s = 1; s <= 14; s++, i++) { const float t = (float)s / 14, t2 = t * t, t3 = t2 * t; auto q = (b * 2.0f + (d - a) * t + (a * 2.0f - b * 5.0f + d * 4.0f - e) * t2 + (b * 3.0f - a - d * 3.0f + e) * t3) * 0.5f; q.y = juce::jlimit(5.0f, 95.0f, q.y);
                        const float l = 0.5f + 0.5f * std::sin((float)i * 0.17f + w.ph), wd = 2.6f * (0.45f + 0.55f * std::abs(std::cos((float)i * 0.07f + w.ph))); if (!(j == 2 && drop > 0.12f && i > 62 && i < 62 + (int)(30 * drop))) { c.line(last.x + 0.5f, last.y + 1.0f, q.x + 0.5f, q.y + 1.0f, wd, juce::Colours::black.withAlpha(0.35f)); c.line(last.x, last.y, q.x, q.y, wd, c.a.withMultipliedBrightness(0.22f + 0.75f * l * l * l)); } last = q; } } }
        }, 0.35f);
        layer([](fx::Canvas &c) { c.g.setColour(Colour(0xe0070302)); c.g.fillRoundedRectangle(c.A / 2 - 28, 4, 56, 12.5f, 2); }, 0);
        layer([this](fx::Canvas &c) { c.text("SPEED " + juce::String(run < 0.02f ? 0.0f : sp, 1) + " %", c.A / 2, 13.2f, 8.8f, c.hi, 0.5f); if (drop > 0.12f) c.text("DROPOUT", c.A / 2, 95, 7.0f, c.a, 0.5f); }, 0.4f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
