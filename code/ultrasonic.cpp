#include "ultrasonic.h"

void ultrasonicBegin()
{
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
}

long getDistanceCM()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    const unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

    if (duration == 0)
    {
        return 999;
    }

    return (long)(duration * 0.0343f / 2.0f);
}

void waitForVisitor()
{
    Serial.println("Waiting for a visitor within 20 cm...");

    uint8_t detectionCount = 0;

    while (detectionCount < 3)
    {
        const long distance = getDistanceCM();

        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.println(" cm");

        if (distance > 0 && distance <= VISITOR_TRIGGER_CM)
        {
            detectionCount++;
        }
        else
        {
            detectionCount = 0;
        }

        delay(200);
    }

    Serial.println("Visitor confirmed within 20 cm.");
    delay(300);
}

void waitForVisitorToLeave()
{
    Serial.println("Waiting for the visitor to move away...");

    uint8_t clearReadings = 0;

    while (clearReadings < 3)
    {
        const long distance = getDistanceCM();

        if (distance == 999 || distance > VISITOR_RELEASE_CM)
        {
            clearReadings++;
        }
        else
        {
            clearReadings = 0;
        }

        delay(300);
    }
}
