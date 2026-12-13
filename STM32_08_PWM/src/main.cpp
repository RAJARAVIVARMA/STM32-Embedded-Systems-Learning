
#include <Arduino.h>

const int RED_LED_PIN = PA6;
const int BUTTON_PIN = PA7;
const int brightnessValues[6] = {0, 51, 102, 153, 204, 255};
volatile int brightnessLevel = 0;

int brightness = 0;

void buttonISR()
{
    brightnessLevel = (brightnessLevel + 1) % 6;
}

void setup()
{
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    analogWriteResolution(8);
    analogWriteFrequency(1000);
    attachInterrupt(
        digitalPinToInterrupt(BUTTON_PIN),
        buttonISR,
        FALLING
    );
}

void loop()
{
    analogWrite(
        RED_LED_PIN,
        brightnessValues[brightnessLevel]
    );
}