#include "audio.h"

HardwareSerial dfSerial(2);
DFRobotDFPlayerMini dfPlayer;

static void playAndWait(uint8_t track, unsigned long durationMs)
{
    // Files must be inside the SD-card folder named: mp3
    // Example: /mp3/0001.mp3
    dfPlayer.playMp3Folder(track);
    delay(durationMs);
}

void audioBegin()
{
    dfSerial.begin(9600, SERIAL_8N1, DFPLAYER_RX_PIN, DFPLAYER_TX_PIN);

    if (!dfPlayer.begin(dfSerial))
    {
        Serial.println("DFPlayer not found. Check wiring and SD card.");
        while (true)
        {
            delay(1000);
        }
    }
    dfPlayer.volume(DFPLAYER_VOLUME);
    Serial.println("DFPlayer ready.");
}

void playHello()
{
    playAndWait(1, TRACK_1_DURATION_MS);
}

void playWelcome()
{
    playAndWait(2, TRACK_2_DURATION_MS);
}

void playClapInstructions()
{
    playAndWait(3, TRACK_3_DURATION_MS);
}

void playNiceToMeetYou()
{
    playAndWait(4, TRACK_4_DURATION_MS);
}

void playGoodbye()
{
    playAndWait(5, TRACK_5_DURATION_MS);
}
