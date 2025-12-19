#include <Arduino.h>

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "LOLIN_HP303B.h"

// -------- WiFi --------
const char* ssid = "Robotics Institute of Kenya";
const char* password = "RObOT1C&#357";

// -------- Flask Server --------
String serverURL = "http://192.168.1.56:5000/api/hp303b";

// -------- OLED --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// -------- HP303B --------
LOLIN_HP303B hp303b;

void setup() {
  Serial.begin(115200);

  // I2C for D1 Mini
  Wire.begin(D2, D1); // SDA, SCL

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  // OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED init failed!");
    while (1);
  }
  display.clearDisplay();
  display.display();

  // HP303B
  if (!hp303b.begin()) {
    Serial.println("HP303B not found!");
    while (1);
  }
}

void loop() {

  int32_t temperature;
  int32_t pressure;
  int16_t oversampling = 7;

  // -------- Read Temperature --------
  if (hp303b.measureTempOnce(temperature, oversampling) != 0) {
    Serial.println("Temperature read error");
    delay(2000);
    return;
  }

  // -------- Read Pressure --------
  if (hp303b.measurePressureOnce(pressure, oversampling) != 0) {
    Serial.println("Pressure read error");
    delay(2000);
    return;
  }

  // Convert temperature to °C
  float tempC = temperature / 100.0;
  float pressurePa = pressure;

  // -------- Serial --------
  Serial.printf(
    "Temp: %.2f C | Pressure: %.2f Pa\n",
    tempC, pressurePa
  );

  // -------- OLED --------
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("HP303B");

  display.setCursor(0, 20);
  display.printf("Temp: %.2f C", tempC);

  display.setCursor(0, 40);
  display.printf("Press: %.0f Pa", pressurePa);

  display.display();

  // -------- Send to MongoDB --------
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;

    http.begin(client, serverURL);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{"
                      "\"temperature\":" + String(tempC) +
                      ",\"pressure\":" + String(pressurePa) +
                      "}";

    int httpResponseCode = http.POST(jsonData);

    Serial.print("Server response: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      Serial.println(http.getString());
    }

    http.end();
  }

  delay(3000);
}
