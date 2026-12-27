#include <Arduino.h>
#include <math.h>

// Pin definitions
const uint8_t THERMISTOR_PIN = A0;
const uint8_t HEATER_RELAY_PIN = 8;

// Thermistor parameters
const float SERIES_RESISTOR = 10000.0;
const float NOMINAL_RESISTANCE = 10000.0;
const float NOMINAL_TEMP_K = 298.15;
const float BETA = 3950.0;

// Temperature settings
const float SETPOINT = 60.0;
const float HYSTERESIS = 3.0;
const float MAX_TEMP = 75.0;

// Relay logic
const uint8_t RELAY_ON = LOW;
const uint8_t RELAY_OFF = HIGH;

bool heaterOn = false;

// Read thermistor temperature
float readTemperature()
{
    int adc = analogRead(THERMISTOR_PIN);

    if (adc <= 0 || adc >= 1023)
        return NAN;

    float resistance =
        SERIES_RESISTOR * adc / (1023.0 - adc);

    float temperatureK =
        1.0 / (
            (1.0 / NOMINAL_TEMP_K) +
            (log(resistance / NOMINAL_RESISTANCE) / BETA)
        );

    return temperatureK - 273.15;
}

// Control heater
void controlHeater(float temperature)
{
    if (temperature >= MAX_TEMP)
    {
        heaterOn = false;
    }
    else if (temperature <= SETPOINT - HYSTERESIS)
    {
        heaterOn = true;
    }
    else if (temperature >= SETPOINT)
    {
        heaterOn = false;
    }

    digitalWrite(
        HEATER_RELAY_PIN,
        heaterOn ? RELAY_ON : RELAY_OFF
    );
}

void setup()
{
    Serial.begin(9600);

    pinMode(HEATER_RELAY_PIN, OUTPUT);
    digitalWrite(HEATER_RELAY_PIN, RELAY_OFF);

    Serial.println("Water Heater Controller Initialized");
}

void loop()
{
    float temperature = readTemperature();

    if (isnan(temperature))
    {
        heaterOn = false;
        digitalWrite(HEATER_RELAY_PIN, RELAY_OFF);

        Serial.println("SENSOR ERROR - HEATER OFF");
        delay(1000);
        return;
    }

    controlHeater(temperature);

    Serial.print("Temperature: ");
    Serial.print(temperature, 2);
    Serial.println(" C");

    Serial.print("Heater: ");
    Serial.println(heaterOn ? "ON" : "OFF");

    Serial.println("----------------------");

    delay(1000);
}
