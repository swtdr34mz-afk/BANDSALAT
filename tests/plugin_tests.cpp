#include "fxtest.h"
enum { WOW, FLUTTER, DROP, HISS, AGE, CRUNCH, TONE, MIX };
void pluginTests()
{
    auto v = values(); for (int k : {WOW, FLUTTER, DROP, HISS, AGE, CRUNCH}) v[(size_t)k] = 0;
    auto in = sine(48000, 2, 1000, -18), o = run(v, in, 48000); std::printf("  all at zero, 1 kHz: %+.2f dB\n", rms(o.L, 48000) - rms(in.L, 48000)); CHECK(std::fabs(rms(o.L, 48000) - rms(in.L, 48000)) < 0.5, "not neutral at zero");
    /* WOW: how far the pitch of a tone wanders, in cents, from crossing to crossing */
    for (float w : {0.3f, 1.0f}) { v[WOW] = w; auto q = run(v, sine(48000, 12, 1000, -12), 48000); std::vector<double> t; for (size_t i = 24000; i + 1 < q.L.size(); i++) if (q.L[i] < 0 && q.L[i + 1] >= 0) t.push_back((double)i + q.L[i] / (q.L[i] - q.L[i + 1])); double lo = 1e9, hi = -1e9; for (size_t i = 0; i + 50 < t.size(); i += 50) { const double c = 1200 * std::log2(48000 * 50 / (t[i + 50] - t[i]) / 1000); lo = std::min(lo, c); hi = std::max(hi, c); } std::printf("  WOW %.0f %%: %.0f to %+.0f cents\n", (double)w * 100, lo, hi); CHECK(hi - lo > (w > 0.5f ? 25 : 1) && hi - lo < 160, "WOW"); }
    v[WOW] = 0; v[AGE] = 1; auto a = run(v, sine(48000, 1, 9000, -18), 48000); CHECK(rms(a.L, 24000) < -33, "AGE does not dull"); v[AGE] = 0;
    v[DROP] = 1; auto d = run(v, sine(48000, 10, 1000, -12), 48000); int quiet = 0; for (size_t i = 0; i + 480 < d.L.size(); i += 480) quiet += rms(d.L, i, i + 480) < -22; std::printf("  DROPOUTS: %.0f %% of the time\n", quiet / 10.0); CHECK(quiet > 30 && quiet < 700, "DROPOUTS"); v[DROP] = 0;
    v[HISS] = 1; Take z; z.L.assign(48000 * 8, 0); z.R = z.L; for (int i = 0; i < 48000; i++) z.L[(size_t)i] = z.R[(size_t)i] = 0.2f * (float)std::sin(i * 0.05); auto h = run(v, z, 48000); std::printf("  HISS: %.0f dB just after the sound, %.0f dB later\n", rms(h.L, 52000, 60000), rms(h.L, 360000)); CHECK(rms(h.L, 52000, 60000) > -60 && rms(h.L, 360000) < -80, "HISS does not end with the music");
}
