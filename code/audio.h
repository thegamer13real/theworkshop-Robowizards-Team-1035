#ifndef AUDIO_H
#define AUDIO_H

#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include "config.h"

void audioBegin();
void playHello();
void playWelcome();
void playClapInstructions();
void playNiceToMeetYou();
void playGoodbye();

#endif
