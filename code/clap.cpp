 #include "clap.h"

void clapBegin()
{
    pinMode(SOUND_SENSOR_PIN, INPUT);
}

static bool clapDetected()
{
    if (digitalRead(SOUND_SENSOR_PIN) != SOUND_ACTIVE_STATE)
    {
        return false;
    }
    delay(20);

    if (digitalRead(SOUND_SENSOR_PIN) != SOUND_ACTIVE_STATE)
    {
        return false;
    }

    // Wait until the sensor pulse ends.
    const unsigned long startedAt = millis();
    while (digitalRead(SOUND_SENSOR_PIN) == SOUND_ACTIVE_STATE)
    {
        if (millis() - startedAt > 500UL)
        {
            break;
        }
        delay(5);
    }
    delay(CLAP_DEBOUNCE_MS);
    return true;
}


uint8_t listenForClaps(unsigned long timeoutMs)
{
    Serial.print("Listening for claps for ");
    Serial.print(timeoutMs / 1000);
    Serial.println(" seconds...");

    delay(CLAP_SENSOR_SETTLE_MS);

    uint8_t clapCount = 0;
    unsigned long lastClapTime = 0;
    const unsigned long listeningStartedAt = millis();

    // Wait for the first clap, but only until timeout.
    while (clapCount == 0)
    {
        if (clapDetected())
        {
            clapCount = 1;
            lastClapTime = millis();

            Serial.println("Clap 1");
            break;
        }

        // Return 0 when no clap is detected.
        if (millis() - listeningStartedAt >= timeoutMs)
        {
            Serial.println("No clap detected.");
            return 0;
        }

        delay(5);
    }

    // After the first clap, count possible second and third claps.
    while (clapCount < 3)
    {
        if (clapDetected())
        {
            clapCount++;
            lastClapTime = millis();

            Serial.print("Clap ");
            Serial.println(clapCount);
        }

        if (millis() - lastClapTime >= CLAP_END_GAP_MS)
        {
            break;
        }

        delay(5);
    }

    return clapCount;
}