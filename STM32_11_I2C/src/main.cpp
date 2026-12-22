#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int GREEN_LED_PIN = PA5;
const int POT_PIN = PA0;

unsigned long previousLcdTime = 0;
unsigned long previousLedTime = 0;

const unsigned long lcdInterval = 250;
const unsigned long ledInterval = 500;

bool ledState = LOW;

void setup()
{
    pinMode(POT_PIN, INPUT_ANALOG);
    pinMode(GREEN_LED_PIN, OUTPUT);

    analogReadResolution(12);

    Wire.setSDA(PB9);
    Wire.setSCL(PB8);
    Wire.begin();

    lcd.init();
    lcd.backlight();
}

void loop()
{
    unsigned long currentTime = millis();

    // Task 1: Toggle green LED

    if (currentTime - previousLedTime >= ledInterval)
    {
        previousLedTime = currentTime;

        ledState = !ledState;

        digitalWrite(GREEN_LED_PIN, ledState);
    }

    // Task 2: Update LCD

    if (currentTime - previousLcdTime >= lcdInterval)
    {
        previousLcdTime = currentTime;

        int adcValue = analogRead(POT_PIN);

        uint32_t voltage_mV =
            (adcValue * 3300UL) / 4095UL;

        lcd.setCursor(0, 0);
        lcd.print("ADC: ");
        lcd.print(adcValue);
        lcd.print("    ");

        lcd.setCursor(0, 1);
        lcd.print("Volt: ");
        lcd.print(voltage_mV);
        lcd.print(" mV   ");
    }
}