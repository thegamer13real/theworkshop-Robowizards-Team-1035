#include "servo.h"
#include <math.h>


// =====================================================
// HOME / REST POSITIONS
// =====================================================

int HOME_POS[SERVO_COUNT] =
{
    90,  // 0 - Left Shoulder
    85,  // 1 - Left Elbow
    90,  // 2 - Left Wrist
    90,  // 3 - Right Shoulder
    0,   // 4 - Right Elbow
    0,   // 5 - Right Wrist
    60,  // 6 - Head
    45,  // 7 - Left Waist
    45   // 8 - Right Waist
};


// Current servo positions

int currentPos[SERVO_COUNT] =
{
    90,
    85,
    90,
    90,
    0,
    0,
    60,
    45,
    45
};


// =====================================================
// JOINT LAG TABLE  (follow through)
// =====================================================
// A real body does not move every joint at the same
// instant. The shoulder leads, the elbow follows, the
// wrist trails last. Everything still arrives together
// at the end of the move, the distal joints just start
// a little later. This single detail removes most of the
// "all servos fire at once" robotic look.
//
// Value = fraction of the move time the joint waits
// before it starts travelling.
// =====================================================

static const float JOINT_LAG[SERVO_COUNT] =
{
    0.02f,  // 0 - Left Shoulder
    0.08f,  // 1 - Left Elbow
    0.16f,  // 2 - Left Wrist
    0.02f,  // 3 - Right Shoulder
    0.08f,  // 4 - Right Elbow
    0.16f,  // 5 - Right Wrist
    0.00f,  // 6 - Head  (leads the movement)
    0.04f,  // 7 - Left Waist
    0.04f   // 8 - Right Waist
};


static EaseMode activeEase = EASE_SMOOTH;


// =====================================================
// GET SAFE ANGLE FOR EACH SERVO
// =====================================================

static int safeAngle(uint8_t channel, int angle)
{
    switch (channel)
    {
        case L_SHOULDER:
            return constrain(
                angle,
                L_SHOULDER_MIN,
                L_SHOULDER_MAX
            );

        case L_ELBOW:
            return constrain(
                angle,
                L_ELBOW_MIN,
                L_ELBOW_MAX
            );

        case L_WRIST:
            return constrain(
                angle,
                L_WRIST_MIN,
                L_WRIST_MAX
            );

        case R_SHOULDER:
            return constrain(
                angle,
                R_SHOULDER_MIN,
                R_SHOULDER_MAX
            );

        case R_ELBOW:
            return constrain(
                angle,
                R_ELBOW_MIN,
                R_ELBOW_MAX
            );

        case R_WRIST:
            return constrain(
                angle,
                R_WRIST_MIN,
                R_WRIST_MAX
            );

        case HEAD_SERVO:
            return constrain(
                angle,
                HEAD_MIN,
                HEAD_MAX
            );

        case L_WAIST_SERVO:
            return constrain(
                angle,
                L_WAIST_MIN,
                L_WAIST_MAX
            );

        case R_WAIST_SERVO:
            return constrain(
                angle,
                R_WAIST_MIN,
                R_WAIST_MAX
            );

        default:
            return constrain(angle, 0, 180);
    }
}


// =====================================================
// ANGLE TO PCA9685 PWM
// =====================================================

static int angleToPulse(int angle)
{
    angle = constrain(angle, 0, 180);

    return map(
        angle,
        0,
        180,
        SERVO_MIN_PULSE,
        SERVO_MAX_PULSE
    );
}


// =====================================================
// SET SINGLE SERVO SAFELY
// =====================================================

void setServo(uint8_t channel, int angle)
{
    if (channel >= SERVO_COUNT)
    {
        return;
    }

    // Apply individual servo safety limit
    angle = safeAngle(channel, angle);

    // Store actual commanded position
    currentPos[channel] = angle;

    // Send PWM
    pwm.setPWM(
        channel,
        0,
        angleToPulse(angle)
    );
}


// =====================================================
// SERVO INITIALIZATION
// =====================================================

void servoBegin()
{
    for (uint8_t i = 0; i < SERVO_COUNT; i++)
    {
        setServo(i, HOME_POS[i]);
    }

    delay(500);
}


// =====================================================
// EASING
// =====================================================

void setEase(EaseMode mode)
{
    activeEase = mode;
}


// Input and output are both 0.0 to 1.0
static float applyEase(float t)
{
    if (t <= 0.0f)
    {
        return 0.0f;
    }

    if (t >= 1.0f)
    {
        return 1.0f;
    }

    switch (activeEase)
    {
        case EASE_LINEAR:
            return t;

        case EASE_IN:
            // Accelerating from zero speed
            return t * t;

        case EASE_OUT:
            // Decelerating to zero speed
            return t * (2.0f - t);

        case EASE_SNAP:
            {
                // Very quick departure, hard settle
                const float inv = 1.0f - t;
                return 1.0f - (inv * inv * inv * inv);
            }

        case EASE_SMOOTH:
        default:
            // Classic smoothstep: 3t^2 - 2t^3
            return t * t * (3.0f - (2.0f * t));
    }
}


// =====================================================
// MOVE ALL 9 SERVOS
// =====================================================
// Improvements over a plain linear ramp:
//
// 1. Eased velocity instead of constant velocity, so
//    each pose starts and settles softly.
// 2. Per joint follow through, so the wrist trails the
//    elbow which trails the shoulder.
// 3. Deadline based step timing, so the pose really
//    takes moveTimeMs and does not drift longer because
//    of I2C transfer time. Choreography length becomes
//    predictable.
// 4. Update rate matched to the 50 Hz servo frame. There
//    is no point writing faster than the servo can react,
//    and not writing wasted frames leaves I2C bandwidth
//    free, which removes buzzing and twitching.
// 5. Servos that are not moving in this pose, and repeated
//    identical angles, are never written at all.
// =====================================================

void movePose(
    int leftShoulder,
    int leftElbow,
    int leftWrist,

    int rightShoulder,
    int rightElbow,
    int rightWrist,

    int head,

    int leftWaist,
    int rightWaist,

    unsigned long moveTimeMs
)
{
    int target[SERVO_COUNT] =
    {
        leftShoulder,
        leftElbow,
        leftWrist,

        rightShoulder,
        rightElbow,
        rightWrist,

        head,

        leftWaist,
        rightWaist
    };


    // =================================================
    // IMPORTANT:
    // Apply safety limits BEFORE starting movement.
    // =================================================

    for (uint8_t i = 0; i < SERVO_COUNT; i++)
    {
        target[i] = safeAngle(i, target[i]);
    }


    // =================================================
    // Store starting positions
    // =================================================

    int start[SERVO_COUNT];

    for (uint8_t i = 0; i < SERVO_COUNT; i++)
    {
        start[i] = currentPos[i];
    }


    // =================================================
    // Work out how many update steps this pose gets
    // =================================================

    unsigned long duration = moveTimeMs;

    if (duration < MOTION_MIN_MOVE_MS)
    {
        duration = MOTION_MIN_MOVE_MS;
    }

    int steps = (int)(duration / SERVO_UPDATE_MS);

    if (steps < 4)
    {
        steps = 4;
    }

    if (steps > MOTION_MAX_STEPS)
    {
        steps = MOTION_MAX_STEPS;
    }


    // =================================================
    // Smooth movement
    // =================================================

    const unsigned long startedAt = millis();

    for (int step = 1; step <= steps; step++)
    {
        const float t = (float)step / (float)steps;

        for (uint8_t i = 0; i < SERVO_COUNT; i++)
        {
            // This joint is not part of the pose change.
            if (target[i] == start[i])
            {
                continue;
            }

            float jointT = t;

#if MOTION_FOLLOW_THROUGH
            const float lag = JOINT_LAG[i];

            if (lag > 0.0f)
            {
                jointT = (t - lag) / (1.0f - lag);

                if (jointT < 0.0f)
                {
                    jointT = 0.0f;
                }
            }
#endif

            const float eased = applyEase(jointT);

            const int angle =
                start[i] +
                (int)lroundf(
                    (float)(target[i] - start[i]) * eased
                );

            // Skip redundant I2C writes.
            if (angle != currentPos[i])
            {
                setServo(i, angle);
            }
        }

        // Hold this step until its scheduled moment.
        const unsigned long deadline =
            startedAt +
            ((duration * (unsigned long)step) / (unsigned long)steps);

        while ((long)(millis() - deadline) < 0)
        {
            delay(1);
        }
    }


    // Guarantee the exact target is reached.
    for (uint8_t i = 0; i < SERVO_COUNT; i++)
    {
        if (currentPos[i] != target[i])
        {
            setServo(i, target[i]);
        }
    }
}


// =====================================================
// HOLD A POSE
// =====================================================
// A dead still freeze looks like the robot switched off.
// A freeze with a couple of degrees of slow sway looks
// like a dancer holding a position. The exact pose is
// restored at the end so the next move starts clean.
// =====================================================

void holdPose(unsigned long holdMs)
{
    if (holdMs == 0)
    {
        return;
    }

#if MOTION_BREATHING

    const int baseHead      = currentPos[HEAD_SERVO];
    const int baseLShoulder = currentPos[L_SHOULDER];
    const int baseRShoulder = currentPos[R_SHOULDER];

    const unsigned long startedAt = millis();

    while (millis() - startedAt < holdMs)
    {
        const float phase =
            ((float)(millis() - startedAt) / (float)MOTION_BREATH_MS)
            * 6.2831853f;

        const int offset =
            (int)lroundf(sinf(phase) * (float)MOTION_BREATH_DEG);

        setServo(HEAD_SERVO, baseHead + offset);
        setServo(L_SHOULDER, baseLShoulder + offset);
        setServo(R_SHOULDER, baseRShoulder - offset);

        delay(SERVO_UPDATE_MS);
    }

    setServo(HEAD_SERVO, baseHead);
    setServo(L_SHOULDER, baseLShoulder);
    setServo(R_SHOULDER, baseRShoulder);

#else

    delay(holdMs);

#endif
}


// =====================================================
// RETURN TO HOME
// =====================================================

void homePosition(unsigned int moveTimeMs)
{
    setEase(EASE_OUT);

    movePose(
        HOME_POS[L_SHOULDER],
        HOME_POS[L_ELBOW],
        HOME_POS[L_WRIST],

        HOME_POS[R_SHOULDER],
        HOME_POS[R_ELBOW],
        HOME_POS[R_WRIST],

        HOME_POS[HEAD_SERVO],

        HOME_POS[L_WAIST_SERVO],
        HOME_POS[R_WAIST_SERVO],

        moveTimeMs
    );

    setEase(EASE_SMOOTH);
}
