#include "config.h"
#include "servo.h"
#include "ultrasonic.h"
#include "clap.h"
#include "audio.h"
#include "fsm.h"

void setup()
{
    Serial.begin(115200);
    delay(500);

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    // Fast mode I2C. Nine servos are refreshed every 20 ms
    // during a dance. At the default 100 kHz those writes eat
    // a noticeable slice of each frame, which shows up as
    // small stalls in a smooth sweep. The PCA9685 is happy at
    // 400 kHz and the extra headroom keeps motion even.
    Wire.setClock(400000);

    pwm.begin();
    pwm.setPWMFreq(50);

    servoBegin();
    ultrasonicBegin();
    clapBegin();
    audioBegin();

    Serial.println("Bob-eshwar is ready.");
}

void loop()
{
    robotFSM();
}
