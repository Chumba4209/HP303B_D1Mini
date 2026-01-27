#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <LOLIN_HP303B.h>

//  WiFi Credentials 
const char* ssid = "Lukrasta";
const char* password = "Cycy12345";

//  Flask Server 
const char* serverURL = "http://192.168.100.4:5000/api/hp303b";

//  OLED Setup 
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//  HP303B Sensor 
LOLIN_HP303B hp303b;

// Oversampling (0–7)
int16_t oversampling = 7;

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("\nStarting HP303B System...");

  // I2C (D1 Mini)
  Wire.begin(D2, D1); // SDA=D2, SCL=D1

  //  WiFi 
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  //  OLED 
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED init failed!");
    while (1);
  }

  display.clearDisplay();
  display.display();

  //  HP303B 
  hp303b.begin();

  Serial.println("Setup complete!");
}

void loop() {
  int32_t temperature;
  int32_t pressure;

  //  Read Temperature 
  int16_t retTemp = hp303b.measureTempOnce(temperature, oversampling);

  //  Read Pressure 
  int16_t retPress = hp303b.measurePressureOnce(pressure, oversampling);

  if (retTemp != 0 || retPress != 0) {
    Serial.println("Sensor read failed!");
    delay(2000);
    return;
  }

  // Convert values
  float tempC = temperature / 100.0;     // °C
  float pressurePa = pressure;            // Pa

  //  Serial Output 
  Serial.printf("Temp: %.2f C | Pressure: %.0f Pa\n",
                tempC, pressurePa);

  //  OLED Display 
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("HP303B Sensor");

  display.setCursor(0, 20);
  display.printf("Temp: %.2f C", tempC);

  display.setCursor(0, 40);
  display.printf("Press: %.0f Pa", pressurePa);

  display.display();

  // Send to Flask 
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    http.begin(client, serverURL);
    http.addHeader("Content-Type", "application/json");

    String jsonData =
      "{\"temperature\":" + String(tempC, 2) +
      ",\"pressure\":" + String(pressurePa, 0) + "}";

    int httpResponseCode = http.POST(jsonData);

    Serial.print("Server response: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println(response);
    } else {
      Serial.println("POST failed");
    }

    http.end();
  } else {
    Serial.println("WiFi disconnected!");
  }

  delay(5000);
}