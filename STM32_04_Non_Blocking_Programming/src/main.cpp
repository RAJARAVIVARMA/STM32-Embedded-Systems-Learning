
#include <Arduino.h>

const int LED_PIN = PA5;
const int builtin_red_LED_PIN = PA6;
const int BUTTON_PIN = PA7;

unsigned long previousTime = 0;
const unsigned long interval = 500;

bool ledState = LOW;

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    pinMode(builtin_red_LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop()
{ 
    unsigned long currentTime = millis();
    int buttonState = digitalRead(BUTTON_PIN);

    if (currentTime - previousTime >= interval)
    {
        previousTime = currentTime;

        ledState = !ledState;

        digitalWrite(LED_PIN, ledState);
    }
    if (buttonState == LOW)
    { 
      digitalWrite(builtin_red_LED_PIN, HIGH);
    }
    else{
      digitalWrite(builtin_red_LED_PIN, LOW);
    }
}
