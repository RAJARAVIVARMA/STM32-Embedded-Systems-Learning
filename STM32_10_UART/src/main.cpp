#include <Arduino.h>

const int GREEN_LED_PIN = PA5;
const int POT_PIN = PA0;
const int RED_LED_PIN = PA6;

unsigned long previousTime = 0;
const unsigned long interval = 1000;

void setup()
{
    pinMode(POT_PIN, INPUT_ANALOG);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);

    analogReadResolution(12);
    analogWriteResolution(8);
    analogWriteFrequency(1000);

    Serial.begin(115200);

    Serial.println("Send 1 for ON");
    Serial.println("Send 0 for OFF");
}

void loop()
{
    int adcValue = analogRead(POT_PIN);

    int brightness = map(adcValue, 0, 4095, 0, 255);

    uint32_t voltage_mV = (adcValue * 3300UL) / 4095UL;

    analogWrite(RED_LED_PIN, brightness);

    if (Serial.available() > 0)
    {
        char command = Serial.read();

        if (command == '1')
        {
            digitalWrite(GREEN_LED_PIN, HIGH);
            Serial.println("LED ON");
        }
        else if (command == '0')
        {
            digitalWrite(GREEN_LED_PIN, LOW);
            Serial.println("LED OFF");
        }
    }

    unsigned long currentTime = millis();

    if (currentTime - previousTime >= interval)
    {
        previousTime = currentTime;

        Serial.print("ADC: ");
        Serial.print(adcValue);

        Serial.print(" | Voltage: ");
        Serial.print(voltage_mV);

        Serial.print(" mV | PWM: ");
        Serial.println(brightness);
    }
}