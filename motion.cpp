#include "motion.h"


// =====================================================
// HOW THIS FILE WORKS
// =====================================================
// The old version listed poses inline inside a for loop.
// That made long routines impossible to write without
// hundreds of repeated lines, and it made every cycle
// identical.
//
// Now each dance is built from reusable PHRASES. A phrase
// is a short musical figure of 3 to 8 poses. A routine is
// an intro, then two different core sections that repeat,
// then a finale. Repeating a phrase a different number of
// times, at a different tempo, in a different order gives
// a long varied routine from a small amount of data.
//
//
// EVERY POSE HERE STAYS INSIDE YOUR config.h LIMITS
// =====================================================
// This matters. In the previous choreography many poses
// asked for angles the limits could not give:
//
//   head asked for 110 to 120, HEAD_MAX is 90
//   left elbow asked for 93 to 120, L_ELBOW_MAX is 85
//   right elbow asked for 122 to 125, R_ELBOW_MAX is 90
//   shoulders asked for 135 to 145, the max is 130
//
// Those poses were silently clamped, so several servos sat
// frozen at their end stop while the others kept moving.
// That is what made the dance look stiff and snatchy. All
// angles below are inside the limits, so every joint that
// is written actually travels.
//
// Working ranges used here:
//   shoulders  50 to 130   (kept symmetric around 90)
//   elbows      0 to  85
//   wrists      0 to  90
//   head       30 to  90   (centre 60)
//
//
// LEFT AND RIGHT ARE MIRRORED IN HARDWARE
// =====================================================
// Your HOME_POS shows it: left elbow rests at 85 while
// right elbow rests at 0, left wrist rests at 90 while
// right wrist rests at 0. The two arms are mounted facing
// each other, so the same physical shape needs opposite
// numbers:
//
//   right shoulder = 180 - left shoulder
//   right elbow    =  85 - left elbow
//   right wrist    =  90 - left wrist
//
// KF_SYM below does that arithmetic for you, so a
// symmetric pose really looks symmetric on the robot
// instead of looking like two unrelated arms. That single
// correction does more for "natural" than any timing tweak.
// =====================================================


// =====================================================
// KEYFRAME STRUCTURE
// =====================================================

struct DanceFrame
{
    uint8_t  ls;    // left shoulder
    uint8_t  le;    // left elbow
    uint8_t  lw;    // left wrist

    uint8_t  rs;    // right shoulder
    uint8_t  re;    // right elbow
    uint8_t  rw;    // right wrist

    uint8_t  head;

    uint16_t ms;    // travel time into this pose
    uint16_t hold;  // extra time to sit in this pose
    uint8_t  ease;  // EASE_SMOOTH / LINEAR / IN / OUT / SNAP
    int8_t   sway;  // -1 lean right, 0 centre, +1 lean left
};


// Free pose. All nine values written out.
#define KF(ls, le, lw, rs, re, rw, hd, t, h, e, sw) \
    { ls, le, lw, rs, re, rw, hd, t, h, e, sw }


// Symmetric pose. Give the LEFT arm only, the right arm
// is mirrored automatically.
#define KF_SYM(sh, el, wr, hd, t, h, e, sw)          \
    { (uint8_t)(sh),                                 \
      (uint8_t)(el),                                 \
      (uint8_t)(wr),                                 \
      (uint8_t)(180 - (sh)),                         \
      (uint8_t)(85  - (el)),                         \
      (uint8_t)(90  - (wr)),                         \
      (uint8_t)(hd), t, h, e, sw }


// Mirror image of a free pose. Pass exactly the same
// numbers as the KF you want reflected and you get the
// other side of the body for free, head turn included.
#define KF_MIR(ls, le, lw, rs, re, rw, hd, t, h, e, sw) \
    { (uint8_t)(180 - (rs)),                            \
      (uint8_t)(85  - (re)),                            \
      (uint8_t)(90  - (rw)),                            \
      (uint8_t)(180 - (ls)),                            \
      (uint8_t)(85  - (le)),                            \
      (uint8_t)(90  - (lw)),                            \
      (uint8_t)(120 - (hd)), t, h, e, (int8_t)(-(sw)) }


#define FRAME_COUNT(a) (uint8_t)(sizeof(a) / sizeof((a)[0]))


// =====================================================
// PLAYBACK
// =====================================================

static uint16_t tempoPercent = DANCE_TEMPO_PERCENT;


static void setTempo(uint16_t percent)
{
    if (percent < 40)
    {
        percent = 40;
    }

    tempoPercent = percent;
}


static unsigned long scaleTime(uint16_t ms)
{
    return ((unsigned long)ms * (unsigned long)tempoPercent) / 100UL;
}


static void playPhrase(
    const DanceFrame *frames,
    uint8_t frameCount,
    uint8_t repeats
)
{
    for (uint8_t r = 0; r < repeats; r++)
    {
        for (uint8_t i = 0; i < frameCount; i++)
        {
            const DanceFrame &f = frames[i];

            setEase((EaseMode)f.ease);

            const int lWaist =
                WAIST_CENTER + (f.sway * WAIST_SWAY_DEG);

            const int rWaist =
                WAIST_CENTER - (f.sway * WAIST_SWAY_DEG);

            movePose(
                f.ls, f.le, f.lw,
                f.rs, f.re, f.rw,
                f.head,
                lWaist, rWaist,
                scaleTime(f.ms)
            );

            if (f.hold > 0)
            {
                holdPose(scaleTime(f.hold));
            }
        }
    }
}


// =====================================================
// BHANGRA PHRASES
// Character: high arms, sharp shoulder pops, driving pulse
// =====================================================

// Rise out of rest into the Bhangra ready position.
static const DanceFrame BH_INTRO[] =
{
    KF_SYM(100, 70, 75, 60,  900,   0, EASE_IN,     0),
    KF_SYM(115, 45, 50, 52,  700,   0, EASE_SMOOTH, 0),
    KF_SYM(125, 25, 25, 45,  600, 220, EASE_OUT,    0)
};

// The signature move. One arm punches up, head snaps to
// that side, then the whole thing reflects.
static const DanceFrame BH_POP[] =
{
    KF    (128, 15, 20,  95, 55, 60, 42,  300,  0, EASE_SNAP,   1),
    KF    (112, 40, 45,  95, 50, 55, 60,  280,  0, EASE_SMOOTH, 0),
    KF_MIR(128, 15, 20,  95, 55, 60, 42,  300,  0, EASE_SNAP,   1),
    KF_MIR(112, 40, 45,  95, 50, 55, 60,  280,  0, EASE_SMOOTH, 0)
};

// Both arms pump together on the beat.
static const DanceFrame BH_DOUBLE[] =
{
    KF_SYM(125, 20, 20, 45,  240,  0, EASE_SNAP,   0),
    KF_SYM(100, 60, 65, 60,  260,  0, EASE_SMOOTH, 0),
    KF_SYM(128, 12, 15, 40,  220,  0, EASE_SNAP,   0),
    KF_SYM( 95, 68, 72, 66,  280,  0, EASE_OUT,    0)
};

// Long flowing sweep across the body, head tracking hands.
static const DanceFrame BH_CROSS[] =
{
    KF    (120, 30, 30,  70, 30, 35, 45,  340,  0, EASE_SMOOTH, 1),
    KF    (105, 50, 55,  85, 40, 45, 55,  320,  0, EASE_LINEAR, 0),
    KF_MIR(120, 30, 30,  70, 30, 35, 45,  340,  0, EASE_SMOOTH, 1),
    KF_MIR(105, 50, 55,  85, 40, 45, 55,  320,  0, EASE_LINEAR, 0),
    KF_SYM(122, 28, 30, 60,  360,  0, EASE_SMOOTH, 0),
    KF_SYM(108, 55, 58, 60,  340,  0, EASE_OUT,    0)
};

// Breather. Sinks low, holds, then drives back up high.
static const DanceFrame BH_DIP[] =
{
    KF_SYM( 75, 78, 80, 80,  520,   0, EASE_IN,     0),
    KF_SYM( 70, 82, 85, 88,  380, 200, EASE_SMOOTH, 0),
    KF_SYM(110, 40, 40, 50,  520,   0, EASE_OUT,    0),
    KF_SYM(126, 18, 18, 42,  420, 160, EASE_SNAP,   0)
};

// Double time. Small fast alternations, the energy peak.
static const DanceFrame BH_FAST[] =
{
    KF    (126, 18, 22,  92, 52, 58, 45,  180,  0, EASE_SNAP, 1),
    KF_MIR(126, 18, 22,  92, 52, 58, 45,  180,  0, EASE_SNAP, 1),
    KF    (120, 25, 30,  96, 48, 52, 50,  170,  0, EASE_SNAP, 1),
    KF_MIR(120, 25, 30,  96, 48, 52, 50,  170,  0, EASE_SNAP, 1),
    KF    (128, 14, 18,  90, 56, 62, 42,  170,  0, EASE_SNAP, 1),
    KF_MIR(128, 14, 18,  90, 56, 62, 42,  170,  0, EASE_SNAP, 1),
    KF_SYM(124, 22, 24, 60,  180,  0, EASE_SNAP, 0),
    KF_SYM(104, 58, 60, 60,  190,  0, EASE_OUT,  0)
};

// Wind down, wind up, big victory pose, settle.
static const DanceFrame BH_FINISH[] =
{
    KF_SYM(118, 35, 35, 55,  400,    0, EASE_SMOOTH, 0),
    KF_SYM( 70, 80, 82, 85,  350,    0, EASE_IN,     0),
    KF_SYM(128,  6,  9, 35,  550, 1300, EASE_SNAP,   0),
    KF_SYM(112, 45, 45, 60,  700,    0, EASE_SMOOTH, 0)
};


// =====================================================
// GARBA PHRASES
// Character: circular, graceful, taali claps, 3 beat feel
// =====================================================

static const DanceFrame GB_INTRO[] =
{
    KF_SYM(100, 60, 60, 60,  900,   0, EASE_IN,     0),
    KF_SYM(112, 35, 45, 55,  800,   0, EASE_SMOOTH, 0),
    KF_SYM(122, 22, 30, 60,  700, 240, EASE_OUT,    0)
};

// Wide circular arc, one side to the other, no braking
// in the middle so it reads as one continuous circle.
static const DanceFrame GB_SWEEP[] =
{
    KF    (126, 20, 25,  78, 25, 30, 42,  420,  0, EASE_SMOOTH, 1),
    KF    (118, 32, 38,  88, 34, 40, 50,  400,  0, EASE_LINEAR, 1),
    KF_SYM(112, 40, 45, 60,  420,  0, EASE_LINEAR, 0),
    KF_MIR(118, 32, 38,  88, 34, 40, 50,  400,  0, EASE_LINEAR, 1),
    KF_MIR(126, 20, 25,  78, 25, 30, 42,  420,  0, EASE_SMOOTH, 1),
    KF_SYM(115, 38, 42, 60,  440,  0, EASE_OUT,    0)
};

// Taali. Hands meet in front on the accent, then open wide.
static const DanceFrame GB_TAALI[] =
{
    KF    (100, 18, 62,  80, 67, 28, 60,  260,  0, EASE_SNAP, 0),
    KF_SYM(124, 24, 28, 60,  320,  0, EASE_OUT,  0),
    KF    ( 98, 15, 65,  82, 70, 25, 60,  250,  0, EASE_SNAP, 0),
    KF_SYM(120, 30, 34, 60,  330,  0, EASE_OUT,  0)
};

// Two step turn feel, leaning side to side.
static const DanceFrame GB_TWIRL[] =
{
    KF    (128, 16, 20, 100, 40, 45, 40,  380,  0, EASE_SMOOTH, 1),
    KF_MIR(128, 16, 20, 100, 40, 45, 40,  380,  0, EASE_SMOOTH, 1),
    KF_SYM(120, 28, 32, 60,  360,  0, EASE_SMOOTH, 0),
    KF_SYM(104, 55, 58, 60,  380,  0, EASE_OUT,    0)
};

// The slow section. Folds in small, then blooms open.
static const DanceFrame GB_BLOOM[] =
{
    KF_SYM( 92, 72, 74, 68,  700,   0, EASE_IN,     0),
    KF_SYM( 88, 80, 82, 72,  500, 280, EASE_SMOOTH, 0),
    KF_SYM(118, 30, 34, 52,  800,   0, EASE_OUT,    0),
    KF_SYM(126, 20, 24, 60,  600, 220, EASE_SMOOTH, 0)
};

// Double time taali run.
static const DanceFrame GB_FAST_TAALI[] =
{
    KF    (102, 20, 60,  78, 65, 30, 60,  190,  0, EASE_SNAP,   0),
    KF_SYM(122, 26, 30, 60,  180,  0, EASE_OUT,    0),
    KF    (100, 16, 64,  80, 69, 26, 55,  180,  0, EASE_SNAP,   0),
    KF_SYM(124, 22, 26, 65,  180,  0, EASE_OUT,    0),
    KF    (102, 20, 60,  78, 65, 30, 50,  170,  0, EASE_SNAP,   0),
    KF_SYM(126, 18, 22, 70,  170,  0, EASE_OUT,    0),
    KF    ( 98, 14, 66,  82, 71, 24, 60,  170,  0, EASE_SNAP,   0),
    KF_SYM(120, 28, 32, 60,  200,  0, EASE_SMOOTH, 0)
};

static const DanceFrame GB_FINISH[] =
{
    KF_SYM(112, 42, 46, 60,  500,    0, EASE_SMOOTH, 0),
    KF    (100, 16, 62,  80, 69, 28, 60,  400,  320, EASE_SNAP, 0),
    KF_SYM(128, 12, 16, 45,  700, 1200, EASE_OUT,    0),
    KF_SYM(110, 48, 50, 60,  800,    0, EASE_SMOOTH, 0)
};


// =====================================================
// KATHAK PHRASES
// Character: precise wrists, spins, sharp freezes on sam
// =====================================================

static const DanceFrame KT_INTRO[] =
{
    KF_SYM( 96, 66, 68, 60, 1000,   0, EASE_IN,     0),
    KF    (100, 20, 60,  80, 65, 30, 60,  800, 420, EASE_SMOOTH, 0),
    KF_SYM(120, 26, 30, 60,  700,   0, EASE_OUT,    0)
};

// Wrist flourish. Arms stay put, wrists flip on the accent.
// This is where per joint follow through pays off.
static const DanceFrame KT_FLOURISH[] =
{
    KF    (124, 22, 10,  86, 40, 55, 45,  300,  0, EASE_SMOOTH, 1),
    KF    (124, 22, 80,  86, 40, 20, 45,  280,  0, EASE_SNAP,   1),
    KF_MIR(124, 22, 10,  86, 40, 55, 45,  300,  0, EASE_SMOOTH, 1),
    KF_MIR(124, 22, 80,  86, 40, 20, 45,  280,  0, EASE_SNAP,   1),
    KF_SYM(120, 30, 15, 60,  300,  0, EASE_SMOOTH, 0),
    KF_SYM(120, 30, 78, 60,  280,  0, EASE_SNAP,   0)
};

// Chakkar. Arms locked wide while the head sweeps across,
// which reads as a spin without needing a rotating base.
static const DanceFrame KT_CHAKKAR[] =
{
    KF_SYM(128, 14, 40, 32,  260,  0, EASE_SMOOTH, 0),
    KF_SYM(128, 14, 45, 88,  240,  0, EASE_LINEAR, 0),
    KF_SYM(126, 18, 40, 34,  240,  0, EASE_LINEAR, 0),
    KF_SYM(126, 18, 45, 86,  240,  0, EASE_LINEAR, 0)
};

// Sam. Gather, then a hard freeze on the beat.
static const DanceFrame KT_SAM[] =
{
    KF_SYM(112, 40, 44, 60,  380,   0, EASE_IN,     0),
    KF    (126, 12, 20,  84, 55, 58, 40,  320, 750, EASE_SNAP,   1),
    KF_SYM(116, 34, 38, 60,  420,   0, EASE_SMOOTH, 0)
};

// Mudra sequence. Measured hand shapes, left then right.
static const DanceFrame KT_MUDRA[] =
{
    KF    (108, 30, 30,  92, 44, 50, 48,  340,  0, EASE_SMOOTH, 0),
    KF    (118, 20, 55,  84, 52, 40, 56,  320,  0, EASE_SMOOTH, 0),
    KF_MIR(108, 30, 30,  92, 44, 50, 48,  340,  0, EASE_SMOOTH, 0),
    KF_MIR(118, 20, 55,  84, 52, 40, 56,  320,  0, EASE_SMOOTH, 0),
    KF    (104, 22, 58,  76, 63, 32, 60,  360,  0, EASE_SMOOTH, 0),
    KF_SYM(122, 24, 34, 60,  340,  0, EASE_OUT,    0)
};

// Tatkar. Fast accented footwork translated to the arms.
static const DanceFrame KT_TATKAR[] =
{
    KF    (126, 16, 22,  90, 50, 56, 42,  170,  0, EASE_SNAP, 1),
    KF_MIR(126, 16, 22,  90, 50, 56, 42,  170,  0, EASE_SNAP, 1),
    KF    (122, 22, 28,  94, 46, 52, 48,  160,  0, EASE_SNAP, 1),
    KF_MIR(122, 22, 28,  94, 46, 52, 48,  160,  0, EASE_SNAP, 1),
    KF_SYM(124, 20, 26, 60,  160,  0, EASE_SNAP, 0),
    KF_SYM(110, 44, 48, 60,  160,  0, EASE_OUT,  0),
    KF_SYM(126, 14, 20, 60,  160,  0, EASE_SNAP, 0),
    KF_SYM(112, 42, 46, 60,  180,  0, EASE_OUT,  0)
};

// Tihai. Three accelerating accents landing on a final sam.
static const DanceFrame KT_TIHAI[] =
{
    KF_SYM(118, 30, 34, 60,  420,    0, EASE_SMOOTH, 0),
    KF    (128, 10, 18,  82, 58, 60, 38,  340,  220, EASE_SNAP, 1),
    KF_MIR(128, 10, 18,  82, 58, 60, 38,  300,  180, EASE_SNAP, 1),
    KF_SYM(128,  7, 13, 60,  280, 1300, EASE_SNAP,   0),
    KF_SYM(108, 50, 52, 60,  800,    0, EASE_SMOOTH, 0)
};


// =====================================================
// BHANGRA ROUTINE
// intro + (core A + core B) x BHANGRA_CYCLES + finale
// About 85 seconds at 2 cycles.
// =====================================================

void bhangraDance()
{
    Serial.println("Starting Bhangra");

    setTempo(DANCE_TEMPO_PERCENT);

    playPhrase(BH_INTRO, FRAME_COUNT(BH_INTRO), 1);

    for (uint8_t cycle = 0; cycle < BHANGRA_CYCLES; cycle++)
    {
        // Each pass a little quicker, so the piece builds.
        setTempo(
            DANCE_TEMPO_PERCENT -
            (cycle * DANCE_CYCLE_BUILD_PERCENT)
        );

        Serial.print("Bhangra cycle ");
        Serial.println(cycle + 1);

        // ----- core A : establish the groove -----
        playPhrase(BH_POP,    FRAME_COUNT(BH_POP),    4);
        playPhrase(BH_DOUBLE, FRAME_COUNT(BH_DOUBLE), 3);
        playPhrase(BH_CROSS,  FRAME_COUNT(BH_CROSS),  2);
        playPhrase(BH_POP,    FRAME_COUNT(BH_POP),    4);

        // ----- core B : breathe, then drive -----
        playPhrase(BH_DIP,    FRAME_COUNT(BH_DIP),    2);
        playPhrase(BH_FAST,   FRAME_COUNT(BH_FAST),   4);
        playPhrase(BH_DOUBLE, FRAME_COUNT(BH_DOUBLE), 4);
        playPhrase(BH_POP,    FRAME_COUNT(BH_POP),    3);
        playPhrase(BH_FAST,   FRAME_COUNT(BH_FAST),   5);
    }

    setTempo(DANCE_TEMPO_PERCENT);
    playPhrase(BH_FINISH, FRAME_COUNT(BH_FINISH), 1);

    homePosition();
}


// =====================================================
// GARBA ROUTINE
// About 90 seconds at 2 cycles.
// =====================================================

void garbaDance()
{
    Serial.println("Starting Garba");

    setTempo(DANCE_TEMPO_PERCENT);

    playPhrase(GB_INTRO, FRAME_COUNT(GB_INTRO), 1);

    for (uint8_t cycle = 0; cycle < GARBA_CYCLES; cycle++)
    {
        setTempo(
            DANCE_TEMPO_PERCENT -
            (cycle * DANCE_CYCLE_BUILD_PERCENT)
        );

        Serial.print("Garba cycle ");
        Serial.println(cycle + 1);

        // ----- core A : circles and claps -----
        playPhrase(GB_SWEEP,      FRAME_COUNT(GB_SWEEP),      3);
        playPhrase(GB_TAALI,      FRAME_COUNT(GB_TAALI),      4);
        playPhrase(GB_TWIRL,      FRAME_COUNT(GB_TWIRL),      3);

        // ----- core B : slow bloom, then double time -----
        playPhrase(GB_BLOOM,      FRAME_COUNT(GB_BLOOM),      1);
        playPhrase(GB_SWEEP,      FRAME_COUNT(GB_SWEEP),      2);
        playPhrase(GB_FAST_TAALI, FRAME_COUNT(GB_FAST_TAALI), 4);
        playPhrase(GB_TWIRL,      FRAME_COUNT(GB_TWIRL),      2);
        playPhrase(GB_TAALI,      FRAME_COUNT(GB_TAALI),      3);
        playPhrase(GB_FAST_TAALI, FRAME_COUNT(GB_FAST_TAALI), 3);
    }

    setTempo(DANCE_TEMPO_PERCENT);
    playPhrase(GB_FINISH, FRAME_COUNT(GB_FINISH), 1);

    homePosition();
}


// =====================================================
// KATHAK ROUTINE
// About 95 seconds at 2 cycles.
// =====================================================

void kathakDance()
{
    Serial.println("Starting Kathak");

    setTempo(DANCE_TEMPO_PERCENT);

    playPhrase(KT_INTRO, FRAME_COUNT(KT_INTRO), 1);

    for (uint8_t cycle = 0; cycle < KATHAK_CYCLES; cycle++)
    {
        setTempo(
            DANCE_TEMPO_PERCENT -
            (cycle * DANCE_CYCLE_BUILD_PERCENT)
        );

        Serial.print("Kathak cycle ");
        Serial.println(cycle + 1);

        // ----- core A : gesture and spin -----
        playPhrase(KT_FLOURISH, FRAME_COUNT(KT_FLOURISH), 3);
        playPhrase(KT_CHAKKAR,  FRAME_COUNT(KT_CHAKKAR),  4);
        playPhrase(KT_MUDRA,    FRAME_COUNT(KT_MUDRA),    2);
        playPhrase(KT_SAM,      FRAME_COUNT(KT_SAM),      1);
        playPhrase(KT_FLOURISH, FRAME_COUNT(KT_FLOURISH), 2);

        // ----- core B : longer lines, then fast footwork -----
        playPhrase(KT_MUDRA,    FRAME_COUNT(KT_MUDRA),    3);
        playPhrase(KT_TATKAR,   FRAME_COUNT(KT_TATKAR),   4);
        playPhrase(KT_CHAKKAR,  FRAME_COUNT(KT_CHAKKAR),  6);
        playPhrase(KT_SAM,      FRAME_COUNT(KT_SAM),      1);
        playPhrase(KT_FLOURISH, FRAME_COUNT(KT_FLOURISH), 2);
        playPhrase(KT_TATKAR,   FRAME_COUNT(KT_TATKAR),   3);
    }

    setTempo(DANCE_TEMPO_PERCENT);
    playPhrase(KT_TIHAI, FRAME_COUNT(KT_TIHAI), 1);

    homePosition();
}


// =====================================================
// SELECT DANCE USING CLAP COUNT
// =====================================================

void runDance(uint8_t clapCount)
{
    if (clapCount == 1)
    {
        bhangraDance();
    }
    else if (clapCount == 2)
    {
        garbaDance();
    }
    else
    {
        kathakDance();
    }
}
