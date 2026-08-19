#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

extern Adafruit_PWMServoDriver pwm;

// =====================================================
// 1. PCA9685 AND SERVO SETTINGS
// =====================================================
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

#define L_SHOULDER 0
#define L_ELBOW    1
#define L_WRIST    2
#define R_SHOULDER 3
#define R_ELBOW    4
#define R_WRIST    5

// Change channel mappings and total count
#define HEAD_SERVO     6
#define L_WAIST_SERVO  7
#define R_WAIST_SERVO  8

#define SERVO_COUNT    9

// =====================================================
// SERVO SAFETY LIMITS
// =====================================================

// Channel 0 - Left Shoulder
#define L_SHOULDER_MIN 40
#define L_SHOULDER_MAX 130

// Channel 1 - Left Elbow
#define L_ELBOW_MIN 0
#define L_ELBOW_MAX 85

// Channel 2 - Left Wrist
#define L_WRIST_MIN 0
#define L_WRIST_MAX 90

// Channel 3 - Right Shoulder
#define R_SHOULDER_MIN 40
#define R_SHOULDER_MAX 130

// Channel 4 - Right Elbow
#define R_ELBOW_MIN 0
#define R_ELBOW_MAX 90

// Channel 5 - Right Wrist
#define R_WRIST_MIN 0
#define R_WRIST_MAX 90

// Channel 6 - Head
#define HEAD_MIN 30
#define HEAD_MAX 90

// Channel 7 - Left Waist
#define L_WAIST_MIN 45
#define L_WAIST_MAX 45

// Channel 8 - Right Waist
#define R_WAIST_MIN 45
#define R_WAIST_MAX 45

#define SERVO_MIN_PULSE 120
#define SERVO_MAX_PULSE 600



// =====================================================
// 2. SOUND / CLAP SENSOR
// =====================================================
#define SOUND_SENSOR_PIN 23

// Most LM393 sound modules become LOW after a clap.
// Change LOW to HIGH if your module gives a HIGH pulse.
#define SOUND_ACTIVE_STATE HIGH

#define CLAP_DEBOUNCE_MS       220UL
#define CLAP_END_GAP_MS        700UL
#define CLAP_SENSOR_SETTLE_MS 400UL

// =====================================================
// 3. ULTRASONIC SENSOR
// =====================================================
#define TRIG_PIN 18
#define ECHO_PIN 19
#define VISITOR_TRIGGER_CM 20
#define VISITOR_RELEASE_CM 35

// =====================================================
// 4. DFPLAYER MINI
// =====================================================
#define DFPLAYER_RX_PIN 16
#define DFPLAYER_TX_PIN 17

// Speaker Volume 
#define DFPLAYER_VOLUME 90

// Change these values to the actual lengths of your files.
#define TRACK_1_DURATION_MS 5000UL
#define TRACK_2_DURATION_MS 2500UL
#define TRACK_3_DURATION_MS 11000UL
#define TRACK_4_DURATION_MS 1500UL
#define TRACK_5_DURATION_MS 4400UL

#define AFTER_TRACK_1_PAUSE_MS 150UL
#define AFTER_TRACK_2_PAUSE_MS 150UL


// Wait for the first dance command.
#define FIRST_CLAP_TIMEOUT_MS 10000UL

// After completing a dance, wait for another command.
#define AFTER_DANCE_CLAP_TIMEOUT_MS 5000UL

// =====================================================
// 5. MOTION ENGINE SETTINGS
// =====================================================

// Servo update interval in milliseconds.
// The servos run on a 50 Hz PWM frame, which is one new
// position every 20 ms. Writing faster than that cannot
// be obeyed by the servo and only floods the I2C bus,
// which is what causes buzzing and twitching.
// Leave this at 20 unless you raise setPWMFreq.
#define SERVO_UPDATE_MS 20

// Shortest allowed pose transition. Anything quicker than
// this cannot physically be reached by an MG995 and just
// makes it jerk.
#define MOTION_MIN_MOVE_MS 90UL

// Safety cap on interpolation steps for one pose.
#define MOTION_MAX_STEPS 400

// Per joint follow through.
// 1 = wrist trails elbow trails shoulder (natural)
// 0 = every joint starts at the same instant (robotic)
#define MOTION_FOLLOW_THROUGH 1

// Small idle sway while holding a pose, so freezes look
// alive instead of looking like a power cut.
#define MOTION_BREATHING 1
#define MOTION_BREATH_DEG 2
#define MOTION_BREATH_MS  1400UL


// =====================================================
// 6. DANCE SETTINGS
// =====================================================

// Global tempo control, in percent.
// 100 = play the choreography at its written speed.
// 120 = 20 percent slower and more graceful.
//  85 = 15 percent faster and more energetic.
// This replaces the old fixed 1.5x slowdown that used to
// live inside movePose, so written times are now real times.
#define DANCE_TEMPO_PERCENT 100

// Each cycle of a routine gets slightly faster than the
// one before it, which makes a long routine build energy
// instead of looping flat. Percent taken off per cycle.
#define DANCE_CYCLE_BUILD_PERCENT 7

// Torso sway in degrees, added on top of the waist centre.
// Your waist limits are currently locked
// (L_WAIST_MIN == L_WAIST_MAX == 45), so this must stay 0.
// If you later open those limits to, say, 30 and 60, set
// this to about 12 and the whole routine picks up torso
// sway automatically. No choreography edits needed.
#define WAIST_CENTER    45
#define WAIST_SWAY_DEG  0


// =====================================================
// ROUTINE LENGTH
// =====================================================
// These are no longer counts of a short 4 pose loop.
// Each routine is now a full choreographed piece with an
// intro, two different core sections and a finale. The
// cycle count only repeats the core, so the intro and the
// finale still happen exactly once.
//
// Measured routine lengths at DANCE_TEMPO_PERCENT 100:
//
//   cycles   Bhangra   Garba    Kathak
//     1       47.5 s   48.8 s   52.7 s
//     2       85.5 s   87.1 s   94.6 s   <-- recommended
//     3      120.7 s  122.6 s  133.3 s
//
// 2 cycles puts all three dances inside the 1 to 2 minute
// window. Use 3 only if you also lower the tempo number,
// or Kathak runs slightly over two minutes.
// =====================================================

#define BHANGRA_CYCLES 2
#define GARBA_CYCLES   2
#define KATHAK_CYCLES  2

#endif
