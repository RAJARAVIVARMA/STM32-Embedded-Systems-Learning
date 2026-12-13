
#include <Arduino.h>

const int GREEN_LED_PIN = PA5;
const int RED_LED_PIN = PA6;
const int BUTTON_PIN = PA7;

bool greenLedState = LOW;
volatile bool redLedState = LOW;

unsigned long previousTime = 0;
const unsigned long interval = 500;

void buttonISR()
{
    redLedState = !redLedState;
}

void setup()
{
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    attachInterrupt(
        digitalPinToInterrupt(BUTTON_PIN),
        buttonISR,
        FALLING
    );
}

void loop()
{ 
  unsigned long currentTime = millis();
  // Task 1: Green LED blinking
    if (currentTime - previousTime >= interval)
    {
        previousTime = currentTime;
        greenLedState = !greenLedState;

        digitalWrite(GREEN_LED_PIN, greenLedState);
    }

    // Task 2: Update red LED
    digitalWrite(RED_LED_PIN, redLedState);
    
}
