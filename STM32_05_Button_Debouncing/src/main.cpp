
#include <Arduino.h>

const int LED_PIN = PA5;
const int BUTTON_PIN = PA7;

const unsigned long debounceInterval = 50;

unsigned long lastChangeTime = 0;

int previousReading = HIGH;
int stableButtonState = HIGH;

bool ledState = LOW;

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop()
{
    int currentReading = digitalRead(BUTTON_PIN);
    unsigned long currentTime = millis();

    // Detect a change in the raw button signal
    if (currentReading != previousReading)
    {
        lastChangeTime = currentTime;
    }

    // Check whether the signal is stable
    if (currentTime - lastChangeTime >= debounceInterval)
    {
        if (currentReading != stableButtonState)
        {
            stableButtonState = currentReading;

            // Toggle LED only when pressed
            if (stableButtonState == LOW)
            {
                ledState = !ledState;
                digitalWrite(LED_PIN, ledState);
            }
        }
    }

    previousReading = currentReading;
}
