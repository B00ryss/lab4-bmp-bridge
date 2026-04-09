#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <ArduinoJson.h>

Adafruit_BMP085 bmp;
bool sensorReady = false;

void setup() {
    Serial.begin(115200);
    delay(300);

    // ESP32 I2C
    Wire.begin(21, 22);

    sensorReady = bmp.begin();

    if (!sensorReady) {
        Serial.println("[ERROR] Nie znaleziono sensora BMP180.");
    }
}

void loop() {
    if (!sensorReady) {
        Serial.println("[ERROR] Brak komunikacji z BMP180.");
        delay(2000);
        return;
    }

    float temperature = bmp.readTemperature();
    float pressureHpa = bmp.readPressure() / 100.0F;

    if (isnan(temperature) || pressureHpa <= 0.0F) {
        Serial.println("[ERROR] Niepoprawny odczyt z sensora.");
        delay(2000);
        return;
    }

    StaticJsonDocument<200> doc;
    doc["temperature"] = temperature;
    doc["pressureHpa"] = pressureHpa;

    serializeJson(doc, Serial);
    Serial.println();

    delay(2000);
}