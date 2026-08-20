#ifndef SERVO_H
#define SERVO_H

#include "config.h"

extern int HOME_POS[SERVO_COUNT];
extern int currentPos[SERVO_COUNT];

// =====================================================
// MOTION EASING PROFILES
// =====================================================
// The easing profile decides HOW a servo travels from
// its current angle to the target angle. The total travel
// time stays the same, only the velocity curve changes.
//
// EASE_SMOOTH  Slow start, fast middle, slow stop.
//              The default. Use it for normal dancing.
//
// EASE_LINEAR  Constant speed. Use it for long flowing
//              sweeps that must not slow down midway.
//
// EASE_IN      Soft start, arrives at full speed.
//              Use it when sinking down or winding up.
//
// EASE_OUT     Fast start, soft landing.
//              Use it for relaxing back out of a pose.
//
// EASE_SNAP    Very fast start, hard brake at the end.
//              Use it for sharp percussive accents.
// =====================================================

enum EaseMode
{
    EASE_SMOOTH = 0,
    EASE_LINEAR = 1,
    EASE_IN     = 2,
    EASE_OUT    = 3,
    EASE_SNAP   = 4
};

void servoBegin();
void setServo(uint8_t channel, int angle);

// Sets the easing profile used by following movePose calls.
void setEase(EaseMode mode);

void movePose(
    int lShoulder,
    int lElbow,
    int lWrist,

    int rShoulder,
    int rElbow,
    int rWrist,

    int head,

    int lWaist,
    int rWaist,

    unsigned long durationMs
);

// Stays in the current pose. With MOTION_BREATHING on it
// adds a very small idle sway so a freeze still looks alive.
void holdPose(unsigned long holdMs);

void homePosition(unsigned int moveTimeMs = 900);

#endif
