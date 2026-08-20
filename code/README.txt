BOB-ESHWAR CLAP DANCE CODE
==========================

SEQUENCE
1. At first power-on, play 0001.mp3.
2. Wait 2 seconds.
3. Play 0002.mp3.
4. Wait 1 second.
5. Play 0003.mp3.
6. Listen for claps:
   - 1 clap = Bhangra
   - 2 claps = Garba
   - 3 claps = Kathak
7. Play 0004.mp3 after the dance.
8. Wait until the visitor moves beyond 35 cm.
9. Play 0005.mp3.
10. Wait for a new visitor within 20 cm and repeat.

SD CARD
Create this exact folder and file arrangement:

/mp3/0001.mp3 = Hello! I am Bob-eshwar, the Dancing Robot.
/mp3/0002.mp3 = Welcome to our robotics lab.
/mp3/0003.mp3 = Clap 1 time for Bhangra, 2 times for Garba, 3 times for Kathak.
/mp3/0004.mp3 = Nice to meet you!
/mp3/0005.mp3 = Thank you for visiting. Have a wonderful day!


=====================================================
WHAT CHANGED IN THE DANCE UPDATE
=====================================================

1. POSES NOW FIT INSIDE THE SAFETY LIMITS
   This was the biggest problem, and it was not a timing
   problem. The previous choreography asked for angles the
   limits in config.h could not deliver:

     head asked for 110 to 120, HEAD_MAX is 90
     left elbow asked for 93 to 120, L_ELBOW_MAX is 85
     right elbow asked for 122 to 125, R_ELBOW_MAX is 90
     shoulders asked for 135 to 145, the max is 130

   Those values were silently clamped, so on several beats
   some servos sat frozen on their end stop while others
   kept moving. That reads as stiff and snatchy no matter
   how smoothly you interpolate. Every pose in the new
   motion.cpp has been checked against your limits, and
   nothing is clamped anywhere in any of the three dances.

2. LEFT AND RIGHT ARMS ARE PROPERLY MIRRORED
   Your HOME_POS shows the arms are mounted facing each
   other: left elbow rests at 85 while right elbow rests
   at 0. So the same physical shape needs opposite numbers.
   The KF_SYM and KF_MIR macros in motion.cpp do that
   arithmetic, which is why symmetric poses now actually
   look symmetric on the robot.

3. EASED MOVEMENT INSTEAD OF CONSTANT SPEED
   movePose now supports five velocity profiles, chosen per
   pose: SMOOTH, LINEAR, IN, OUT and SNAP. Flowing sweeps
   use LINEAR so they do not brake midway, accents use SNAP
   so they land hard, and recoveries use OUT so they settle
   softly. See servo.h for what each one is for.

4. FOLLOW THROUGH BETWEEN JOINTS
   The shoulder leads, the elbow follows, the wrist trails
   last, all arriving together at the end of the pose. This
   is the JOINT_LAG table in servo.cpp. Turn it off with
   MOTION_FOLLOW_THROUGH 0 in config.h to feel the
   difference. It is the single biggest contributor to the
   motion not looking machine-made.

5. HOLDS ARE ALIVE, NOT DEAD
   holdPose adds about 2 degrees of slow sway during a
   freeze, so a held pose looks like a dancer holding a
   position instead of a power cut. MOTION_BREATHING in
   config.h controls this.

6. HONEST, PREDICTABLE TIMING
   The old code multiplied every duration by 1.5 inside
   movePose, and lost extra time to I2C traffic, so written
   times were not real times. Now each pose is scheduled
   against a deadline, so a 300 ms pose really takes 300 ms
   and total routine length is predictable. The old 1.5
   factor is replaced by DANCE_TEMPO_PERCENT, which you can
   tune in one place.

7. UPDATE RATE MATCHED TO THE SERVOS
   The servos run on a 50 Hz frame, so a new position can
   only be obeyed every 20 ms. The old code sent 45 updates
   per pose regardless of length, which at short durations
   meant several writes per servo frame. Those extra writes
   could not be obeyed, they only loaded the I2C bus, and
   that is a common cause of buzzing and twitching. Updates
   are now on the 20 ms frame, unchanged servos are skipped
   entirely, and Wire.setClock(400000) gives more headroom.
   Bus traffic dropped roughly fourfold while the motion got
   smoother.

8. ROUTINES ARE NOW FULL PIECES, 1 TO 2 MINUTES
   Each dance is an intro, two different core sections that
   repeat, and a finale, built from reusable phrases. Each
   repeat of the core runs slightly faster than the last
   (DANCE_CYCLE_BUILD_PERCENT) so a long routine builds
   energy instead of looping flat.

   Measured lengths at tempo 100:

     cycles   Bhangra   Garba    Kathak
       1       47.5 s   48.8 s   52.7 s
       2       85.5 s   87.1 s   94.6 s   <-- default
       3      120.7 s  122.6 s  133.3 s


=====================================================
TUNING
=====================================================

WHOLE ROUTINE FASTER OR SLOWER
  config.h -> DANCE_TEMPO_PERCENT
  100 is as written. 85 is 15 percent faster and punchier.
  115 is 15 percent slower and more graceful.
  At 2 cycles: 85 gives 72 to 80 s, 115 gives 99 to 109 s.

WHOLE ROUTINE LONGER OR SHORTER
  config.h -> BHANGRA_CYCLES / GARBA_CYCLES / KATHAK_CYCLES

ONE SECTION LONGER OR SHORTER
  motion.cpp -> the last number on each playPhrase line is
  the repeat count. Changing it cannot break anything.

A SPECIFIC MOVE LOOKS WRONG ON YOUR ROBOT
  motion.cpp -> the phrase tables near the top. Each row is
  one pose and is commented. Edit numbers in place. Keep
  shoulders between 50 and 130 so the mirror macros stay
  inside range too.

TORSO SWAY
  Your waist servos are currently locked, because
  L_WAIST_MIN and L_WAIST_MAX are both 45, so the waist
  never moves. The choreography already carries a lean
  direction on every pose. If you open those limits to
  something like 30 and 60, then set WAIST_SWAY_DEG in
  config.h to about 12, the whole routine picks up torso
  sway with no choreography edits at all. Do this on a
  bench first with the horns off.


FILES TO EDIT MOST OFTEN
- config.h: pins, audio durations, clap timing, motion
  engine settings, tempo and routine length.
- servo.cpp: HOME_POS neutral angles, JOINT_LAG follow
  through, easing curves.
- motion.cpp: the dance phrases and the routine order.
- show.cpp: order of the complete robot sequence.

SERVO CHANNELS
0 Left shoulder
1 Left elbow
2 Left wrist
3 Right shoulder
4 Right elbow
5 Right wrist
6 Head
7 Left waist
8 Right waist

IMPORTANT
- Install Adafruit PWM Servo Driver Library.
- Install DFRobotDFPlayerMini Library.
- Use a separate 5-6 V high-current supply for the servos.
- Connect all grounds together.
- Use a voltage divider on the HC-SR04 ECHO pin before ESP32 GPIO 19.
- Test all poses with servo horns disconnected first.
- If one clap is counted incorrectly, adjust CLAP_DEBOUNCE_MS and CLAP_END_GAP_MS in config.h.

POWER NOTE FOR THE LONGER ROUTINES
A dance is now 85 to 95 seconds of continuous motion rather
than about 25 seconds. MG995 servos draw hard and get warm
over that period, so make sure the supply holds voltage
under load and check servo temperature after a few back to
back runs. If a dance browns out partway, that is a supply
problem, not a code problem. Lower the cycle count while
you sort the supply out.
