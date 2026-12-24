/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (BANDSALAT) */
/* BANDSALAT: a tape machine on its last legs. The tape runs through a delay that wanders (wow, flutter), loses contact
 * now and then (dropouts: quieter and duller), hisses while something plays, and gets duller and thinner with AGE. */
#include "FxCore.h"
using namespace fx;

enum { WOW, FLUTTER, DROP, HISS, AGE, CRUNCH, TONE, MIX };
const Spec &fxSpec()
{
    static const Spec s{
        "BANDSALAT", "BANDSALAT", "bandsalat", "BROKEN TAPE", 0xffff4128u, 5, Lay::L1,
        {{"wow", "Wow", 0, 1, 0.3f}, {"flutter", "Flutter", 0, 1, 0.2f}, {"dropouts", "Dropouts", 0, 1, 0.2f}, {"hiss", "Hiss", 0, 1, 0},
         {"age", "Age", 0, 1, 0.35f}, {"crunch", "Crunch", 0, 1, 0.3f}, {"tone", "Tone", -1, 1, 0}, {"mix", "Mix", 0, 1, 1}},
        -1, "", {WOW, DROP, HISS, AGE, MIX}, {WOW, FLUTTER, DROP, HISS, AGE, CRUNCH, TONE, MIX},
        {{"INIT", {}},
         {"GLOVE BOX CASSETTE", {{WOW, 0.35f}, {FLUTTER, 0.35f}, {DROP, 0.3f}, {HISS, 0.25f}, {AGE, 0.6f}, {CRUNCH, 0.45f}}},
         {"SEASICK PAD", {{WOW, 0.75f}, {FLUTTER, 0.1f}, {DROP, 0.05f}, {AGE, 0.3f}, {CRUNCH, 0.2f}, {TONE, -0.2f}}},
         {"EATEN BY THE MACHINE", {{WOW, 1}, {FLUTTER, 0.8f}, {DROP, 0.85f}, {HISS, 0.4f}, {AGE, 0.85f}, {CRUNCH, 0.8f}, {MIX, 0.85f}}}}};
    return s;
}
namespace
{
struct Tape : Engine {
    double sr = 48000; std::vector<float> buf[2]; int w = 0, mask = 0, base = 0; Delay dry[2]; Over4 os[2]; Biquad lp[2][2], hp[2], bump[2], tl[2], th[2], hs[2]; Smooth sMix, sWow, sFl, sCr;
    double ph[4] = {}; float walk = 0, walkTo = 0, drop = 0, dropTo = 0, dlp[2] = {}, age = -1, tone = -9, env = 0, speed = 100, last = 0; int dropN = 0, walkN = 0; unsigned rng = 1234567;
    float rnd() { rng = rng * 1664525u + 1013904223u; return (float)(rng >> 8) / 16777216.0f; }
    int latency() const override { return base + Over4::latency; }
    double tail() const override { return 9; }          /* the hiss stays on the tape for a while after the music */
    void prepare(double r, int) override { sr = r; base = (int)(sr * 0.012); int n = 1; while (n < sr * 0.04) n <<= 1; mask = n - 1; for (auto &b : buf) b.assign((size_t)n, 0); for (auto &d : dry) d.prepare(latency()); for (auto *s : {&sMix, &sWow, &sFl, &sCr}) s->prepare(sr, 40); for (int c = 0; c < 2; c++) hs[c].hp(2500, 0.6, sr); reset(); }
    void reset() override { for (int c = 0; c < 2; c++) { std::fill(buf[c].begin(), buf[c].end(), 0.0f); dry[c].reset(); os[c].reset(); lp[c][0].reset(); lp[c][1].reset(); for (auto *f : {&hp[c], &bump[c], &tl[c], &th[c], &hs[c]}) f->reset(); dlp[c] = 0; } w = 0; for (auto &q : ph) q = 0; walk = walkTo = drop = dropTo = env = last = 0; dropN = walkN = 0; age = -1; tone = -9; rng = 1234567; for (auto *s : {&sMix, &sWow, &sFl, &sCr}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        if (p[AGE] != age) { age = p[AGE]; const double f = std::min(sr * 0.45, 19000 * std::pow(0.17, age)); for (int c = 0; c < 2; c++) { lp[c][0].lp(f, 0.54, sr); lp[c][1].lp(std::min(sr * 0.45, f * 1.2), 1.1, sr); hp[c].hp(18 + 110 * age, 0.7071, sr); bump[c].peak(85, 0.9, 2.5 * age, sr); } }
        if (p[TONE] != tone) { tone = p[TONE]; for (int c = 0; c < 2; c++) { tl[c].shelf(false, 350, -5 * tone, sr); th[c].shelf(true, 2500, 6 * tone, sr); } }
        const float ksm = coef(180, sr), kd = coef(14, sr), kEnv = coef(900, sr); float dMax = 0, sp = 0;
        for (int i = 0; i < n; i++) {
            const float dw = sWow(p[WOW]), df = sFl(p[FLUTTER]); float *io[2] = {L, R};
            const float a = std::max(std::fabs(L[i]), std::fabs(R[i])); env = std::max(a, env * kEnv);
            ph[0] += 0.55 / sr; ph[1] += 1.27 / sr; ph[2] += 7.3 / sr; ph[3] += 11.9 / sr; for (auto &q : ph) if (q >= 1) q -= 1;
            if (--walkN <= 0) { walkN = (int)(sr * (0.15 + 0.4 * rnd())); walkTo = rnd() * 2 - 1; } walk = walkTo + ksm * (walk - walkTo);
            const auto sn = [this](int k) { return (float)std::sin(6.283185307179586 * ph[k]); };
            const float ms = dw * dw * (2.6f * sn(0) + 0.8f * sn(1) + 2.6f * walk) + df * (0.045f * sn(2) + 0.028f * sn(3) * (1 + walk));
            const float rd = (float)base + clamp(ms * 0.001f * (float)sr, -(float)base + 4, (float)base * 1.2f); sp += 1 - (rd - last) ; last = rd;
            /* a dropout: half a dozen a minute up to a few a second, 30 to 200 ms long */
            if (--dropN <= 0) { if (dropTo > 0) { dropTo = 0; dropN = (int)(sr * (0.05 + (0.15 + 5 * (1 - p[DROP])) * rnd() * 2)); } else if (p[DROP] > 0.003f) { dropTo = (0.35f + 0.65f * rnd()) * (0.4f + 0.6f * p[DROP]); dropN = (int)(sr * (0.03 + 0.17 * rnd())); } else dropN = (int)(sr * 0.1); }
            drop = dropTo + kd * (drop - dropTo); dMax = std::max(dMax, drop);
            const float cr = sCr(p[CRUNCH]), dr = 0.3f + 3.0f * cr * cr + 0.5f * cr, mx = sMix(p[MIX]), dg = 1 - 0.92f * drop, dk = 1 - 0.93f * drop;
            for (int c = 0; c < 2; c++) {
                const float in = io[c][i]; buf[c][(size_t)w] = in;
                const float pos = (float)w - rd + (float)(mask + 1); const int k = (int)pos; const float f = pos - (float)k; const auto at = [&](int j) { return buf[c][(size_t)((k + j) & mask)]; };
                const float y0 = at(-1), y1 = at(0), y2 = at(1), y3 = at(2), c1 = 0.5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2 * y2 - 0.5f * y3, c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
                float x = ((c3 * f + c2) * f + c1) * f + y1;
                x = os[c](bump[c](x), [&](float v) { return std::tanh(v * dr) / dr; }) * (1 + 0.35f * cr);
                x += hs[c]((rnd() - 0.5f)) * 0.045f * p[HISS] * p[HISS] * std::min(1.0f, env * 60);
                dlp[c] += dk * (x - dlp[c]); x = dlp[c] * dg;                         /* the tape lifts off the head */
                x = hp[c](lp[c][1](lp[c][0](x))); x = th[c](tl[c](x));
                const float d = dry[c](in); io[c][i] = d + mx * (x - d);
            }
            w = (w + 1) & mask;
        }
        speed = 100 * sp / (float)n; m[0] = speed; m[1] = dMax; m[2] = env; m[3] = walk;
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Tape>(); }
