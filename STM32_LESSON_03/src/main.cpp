
#include <Arduino.h>

const int builtin_green_LED_PIN = PA5;
const int builtin_red_LED_PIN = PA6;
const int BUTTON_PIN = PA7;

void setup()
{
    pinMode(builtin_green_LED_PIN, OUTPUT);
    pinMode(builtin_red_LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop()
{
    int buttonState = digitalRead(BUTTON_PIN);

    if (buttonState == LOW)
    {
        digitalWrite(builtin_green_LED_PIN, HIGH);
        digitalWrite(builtin_red_LED_PIN, LOW);
    }
    else
    {
        digitalWrite(builtin_green_LED_PIN, LOW);
        digitalWrite(builtin_red_LED_PIN, HIGH);
    }
}
