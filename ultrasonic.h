#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "config.h"

void ultrasonicBegin();
long getDistanceCM();
void waitForVisitor();
void waitForVisitorToLeave();

#endif
