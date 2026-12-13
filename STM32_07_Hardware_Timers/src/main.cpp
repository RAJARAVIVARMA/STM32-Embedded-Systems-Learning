
#include <Arduino.h>
#include <HardwareTimer.h>

const int GREEN_LED_PIN = PA5;
const int RED_LED_PIN = PA6;
const int BUTTON_PIN = PA7;

bool greenLedState = LOW;
volatile bool redLedState = LOW;

HardwareTimer myTimer(TIM3);

void timerISR()
{
    greenLedState = !greenLedState;
    digitalWrite(GREEN_LED_PIN, greenLedState);
}

void buttonISR()
{
    redLedState = !redLedState;
}

void setup()
{
    // GPIO configuration
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // Hardware timer configuration
    myTimer.setPrescaleFactor(48000);
    myTimer.setOverflow(250, TICK_FORMAT);
    myTimer.attachInterrupt(timerISR);
    myTimer.resume();

    // Button interrupt configuration
    attachInterrupt(
        digitalPinToInterrupt(BUTTON_PIN),
        buttonISR,
        FALLING
    );
}

void loop()
{
    digitalWrite(RED_LED_PIN, redLedState);
}
