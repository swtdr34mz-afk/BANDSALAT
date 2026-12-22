/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "WOW", u8"Slow wandering of the pitch." },
    { "FLUTTER", u8"Fast trembling of the pitch." },
    { "DROPOUTS", u8"The tape loses contact now and then: quieter and duller for a moment." },
    { "HISS", u8"Tape noise. It stops when the music stops." },
    { "AGE", u8"Older tape: duller, thinner, with a bump in the bass." },
    { "CRUNCH", u8"How hard the tape is driven." },
    { "TONE", u8"Darker to the left, brighter to the right." },
    { "MIX", u8"Dry to wet. Around 50 % the wow turns into a chorus." },
    { "DISPLAY", u8"The tangle. The reels turn as unevenly as it sounds." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"A tape machine on its last legs.", u8"" },
    { 'H', u8"Tangled in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a pad, a piano or a whole beat (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"WOW for the wobble, AGE for the dust." },
    { 'R', u8"STEP 3", u8"DROPOUTS for the scary moments." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
