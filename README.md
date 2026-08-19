# 🤖 Bobeshwar
Where Indian Culture Meets Robotics

Bobeshwar is an interactive dancing robot designed to bring together Indian culture, robotics, music, and technology.

Created for WRO 2026 – Team 1035: THE WORKSHOP ROBOWIZARDS, Bobeshwar is designed to attract visitors at cultural and heritage locations by greeting them, interacting with them, and performing Indian-inspired dance routines.

Bobeshwar isn't just a robot that moves — it's a robot that celebrates culture. 🇮🇳🤖

🌟 Project Overview

Bobeshwar was created with one main idea:

How can robotics be used to make cultural heritage more engaging and interactive?

Instead of simply displaying information, Bobeshwar uses movement, sound, sensors, and interaction to create a memorable experience for visitors.

When a visitor approaches, Bobeshwar can detect their presence, begin its interactive show, communicate through audio, and perform choreographed dance routines.

The project combines:

🤖 Robotics
🇮🇳 Indian culture
🎵 Music and audio
🕺 Choreographed movement
📡 Distance sensing
👏 Clap interaction
💻 Embedded programming
🖨️ 3D-printed components
✨ Features
👋 Visitor Detection

Bobeshwar uses an ultrasonic sensor to detect when a visitor approaches.

The robot can:

Wait for a visitor
Detect someone approaching
Start the show
Perform its interaction and dance sequence
Wait until the visitor leaves
Automatically reset and prepare for the next visitor

The current configuration uses a 20 cm activation distance and a 35 cm release distance.

👏 Clap Interaction

Bobeshwar also includes a sound/clap sensor.

Claps can be used as interaction commands during the show, allowing the visitor to participate instead of simply watching.

The clap system includes debounce and timing controls to make interactions more reliable.

🕺 Indian Dance Routines

Bobeshwar features choreographed routines inspired by Indian dance styles, including:

🪘 Bhangra
🪔 Garba
🎭 Kathak

The dance engine supports configurable tempo, cycles, motion transitions, follow-through, and subtle idle movement.

The default configuration uses 2 cycles for each routine.

🎵 Audio Interaction

Bobeshwar uses a DFPlayer Mini for audio playback.

Audio can be used for:

Greetings
Introduction
Interaction prompts
Dance music
Goodbye messages

The audio system is controlled directly by the robot's firmware.

🤖 9-Servo Motion System

The current version uses 9 servo channels:

Servo	PCA9685 Channel
Left Shoulder	0
Left Elbow	1
Left Wrist	2
Right Shoulder	3
Right Elbow	4
Right Wrist	5
Head	6
Left Waist	7
Right Waist	8

The servos are controlled using a PCA9685 PWM servo driver.

The motion system also includes configurable safety limits for individual joints.

🧠 Intelligent Show System

Bobeshwar uses a Finite State Machine (FSM) to control the robot's behavior.

The robot can transition between different stages of interaction rather than simply running one continuous program.

A simplified flow is:

        ┌──────────────────────┐
        │   Waiting for Visitor │
        └──────────┬───────────┘
                   │
             Visitor detected
                   │
                   ▼
        ┌──────────────────────┐
        │    Start the Show    │
        └──────────┬───────────┘
                   │
                   ▼
        ┌──────────────────────┐
        │   Audio + Movement   │
        │    + Interaction     │
        └──────────┬───────────┘
                   │
              Show finished
                   │
                   ▼
        ┌──────────────────────┐
        │ Wait for Visitor to  │
        │       Leave          │
        └──────────┬───────────┘
                   │
             Visitor leaves
                   │
                   ▼
        ┌──────────────────────┐
        │       Reset          │
        └──────────┬───────────┘
                   │
                   └──────► Repeat

This makes Bobeshwar capable of operating as an interactive attraction rather than a simple pre-programmed animation.

🔧 Hardware

The project currently uses components including:

ESP32-based controller
PCA9685 16-channel PWM servo driver
9 servo motors
Ultrasonic distance sensor
Sound/clap sensor
DFPlayer Mini
Speaker
Custom 3D-printed robot components
External power system
Wiring and supporting electronics

The firmware initializes I²C at 400 kHz and operates the PCA9685 at 50 Hz for servo control.

📐 Sensors
Ultrasonic Sensor
Setting	Value
Trigger Pin	GPIO 18
Echo Pin	GPIO 19
Activation Distance	20 cm
Release Distance	35 cm
Clap Sensor
Setting	Value
Sensor Pin	GPIO 23
Debounce	220 ms
End-of-clap gap	700 ms

These values can be changed in config.h.

🔊 Audio System

The DFPlayer Mini communicates with the controller using a serial connection.

Connection	GPIO
DFPlayer RX	16
DFPlayer TX	17

The volume and audio timing can be configured in config.h.

🧩 Software Architecture

Bobeshwar's code is divided into separate modules instead of putting everything into one large Arduino file.

Bobeshwar
│
├── Bobeshwar_robot_v0.1.ino
│
├── config.h / config.cpp
│
├── servo.h / servo.cpp
│
├── motion.h / motion.cpp
│
├── show.h / show.cpp
│
├── fsm.h / fsm.cpp
│
├── ultrasonic.h / ultrasonic.cpp
│
├── clap.h / clap.cpp
│
├── audio.h / audio.cpp
│
├── Final Circuit.png
│
├── 3D printable files
│
└── README.md

The main Arduino sketch initializes the communication bus, servo driver, servo system, ultrasonic sensor, clap sensor, and audio system before starting the robot's main FSM loop.

⚙️ Motion Engine

Bobeshwar's motion system is designed to make movements smoother and more natural.

It includes:

Smooth servo interpolation
Configurable movement speed
Servo safety limits
Motion follow-through
Idle breathing movement
Dance tempo control
Cycle-based choreography
Maximum motion-step protection

The default servo update interval is 20 ms, matching the 50 Hz PWM frame used by the servo driver.

🕺 Dance Timing

At the default dance tempo, the configured routines have approximately these durations:

Dance	1 Cycle	2 Cycles	3 Cycles
Bhangra	47.5 s	85.5 s	120.7 s
Garba	48.8 s	87.1 s	122.6 s
Kathak	52.7 s	94.6 s	133.3 s

The default configuration uses 2 cycles, keeping the performances roughly within a 1–2 minute range.

🖨️ 3D-Printed Parts

The repository also contains 3D-printable files used in the physical construction of Bobeshwar.

These files can be found directly in the repository alongside the firmware and circuit documentation.

🔌 Circuit

The repository includes the project's final circuit diagram:

Final Circuit.png

Use the diagram together with config.h to understand the current hardware connections.

🚀 Getting Started
1. Clone the repository
git clone https://github.com/thegamer13real/Bobeshwar.git
cd Bobeshwar
2. Open the project

Open:

Bobeshwar_robot_v0.1.ino

in the Arduino IDE or another compatible Arduino development environment.

3. Install the required libraries

The firmware uses libraries including:

Arduino core
Wire
Adafruit PWM Servo Driver
DFPlayer Mini library

Make sure the required libraries are installed before compiling.

4. Check the configuration

Open:

config.h

and verify:

Servo channels
Sensor pins
Audio pins
Servo limits
Visitor distances
Dance settings
Audio timing
5. Connect the hardware

Connect the controller, PCA9685, servos, sensors, DFPlayer Mini, and speaker according to the circuit diagram.

6. Upload the firmware

Upload:

Bobeshwar_robot_v0.1.ino

to the controller.

7. Test Bobeshwar

After startup, the robot initializes its hardware and prints:

Bob-eshwar is ready.

The robot can then begin its visitor interaction system.

🎯 Project Goals

Bobeshwar was developed with several goals in mind:

🇮🇳 Preserve and Promote Culture

Use technology to make Indian cultural experiences more interactive and engaging.

🤖 Make Robotics Approachable

Show how robotics can be used outside traditional industrial applications.

👥 Encourage Interaction

Allow visitors to participate in the experience rather than simply observing.

🏛️ Support Heritage Tourism

Create an attraction that could potentially be used in museums, cultural centers, exhibitions, and heritage locations.

💡 Combine Creativity and Engineering

Bring together mechanical design, electronics, programming, music, choreography, and storytelling in one project.

🏆 WRO 2026

Team: 1035
Team Name: THE WORKSHOP ROBOWIZARDS
Project: Bobeshwar
Competition: World Robot Olympiad 2026

Bobeshwar represents our attempt to explore how robotics can connect people with culture in a fun and memorable way.

📸 Project Media

Recommended repository media:

Robot photographs
Circuit diagram
Short demonstration video
Dance demonstration
3D model renders
Build-process photographs

💡 Adding a strong hero image or short GIF near the top of this README would make the GitHub project much more visually impressive.

🛠️ Future Improvements

Possible future development includes:

🎤 Voice interaction
👋 More visitor gestures
🕺 Additional Indian dance styles
🧠 More intelligent visitor interaction
📱 Remote configuration
🌐 Web-based monitoring
🎵 More audio languages
💡 LED lighting effects
🎭 More expressive head movement
🏛️ Dedicated heritage-site modes
📊 Visitor interaction statistics
🔋 Improved power management
