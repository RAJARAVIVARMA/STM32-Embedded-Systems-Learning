#include <Arduino.h>

const int POT_PIN = PA0;
const int GREEN_LED_PIN =PA5;
const int RED_LED_PIN = PA6;

unsigned long previousTime = 0;
const unsigned long interval = 500;

bool ledState = LOW;
void setup()
{
    pinMode(POT_PIN, INPUT_ANALOG);
    pinMode(GREEN_LED_PIN,OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);

    analogReadResolution(12);
    analogWriteResolution(8);
    analogWriteFrequency(1000);
}

void loop()
{   
    unsigned long currentTime = millis();

    if (currentTime - previousTime >= interval)
    {
        previousTime = currentTime;

        ledState = !ledState;

        digitalWrite(GREEN_LED_PIN, ledState);
    }
    
    int adcValue = analogRead(POT_PIN);

    int brightness = map(adcValue, 0, 4095, 0, 255);

    analogWrite(RED_LED_PIN, brightness);
}