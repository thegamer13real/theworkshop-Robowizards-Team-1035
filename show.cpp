#include "show.h"

void runRobotShow()
{
    homePosition();

    // Wait here until the ultrasonic sensor detects
    // a visitor at 20 cm or closer.
    waitForVisitor();

    Serial.println("Visitor detected. Starting audio sequence.");

    // 0001.mp3: Hello! I am Bob-eshwar, the Dancing Robot.
    playHello();
    delay(AFTER_TRACK_1_PAUSE_MS);

    // 0002.mp3: Welcome to our robotics lab.
    playWelcome();
    delay(AFTER_TRACK_2_PAUSE_MS);

    // 0003.mp3: Clap instructions.
    playClapInstructions();

    // First 10-second clap opportunity.
    uint8_t clapCount = listenForClaps(FIRST_CLAP_TIMEOUT_MS);

    // If there was no clap, repeat 0003.mp3 once.
    if (clapCount == 0)
    {
        Serial.println("Repeating clap instructions.");

        playClapInstructions();

        // Second and final 10-second clap opportunity.
        clapCount = listenForClaps(FIRST_CLAP_TIMEOUT_MS);  
    }

    // Dance only when a clap command was received.
    while (clapCount > 0)
    {
        Serial.print("Clap command received: ");
        Serial.println(clapCount);

        // 1 clap = Bhangra
        // 2 claps = Garba
        // 3 claps = Kathak
        runDance(clapCount);

        Serial.println("Dance finished.");
        Serial.println("Waiting 5 seconds for another dance command.");

        // After each dance, accept another command for 5 seconds.
        clapCount = listenForClaps(AFTER_DANCE_CLAP_TIMEOUT_MS);
    }

    // No clap for 5 seconds after dance,
    // or no clap during both 10-second instruction periods.
    playNiceToMeetYou();  // 0004.mp3

    // 0005.mp3: Thank you for visiting. Have a wonderful day!
    playGoodbye();

    // Use the ultrasonic sensor for the farewell.
    waitForVisitorToLeave();

    homePosition();
}
