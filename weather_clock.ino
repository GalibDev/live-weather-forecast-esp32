#include <WiFi.h>
#include <Wire.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= WiFi =================
const char* ssid = "Abdullah";
const char* password = "82546521";

// ================= Time =================
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 6 * 3600;   // Bangladesh GMT+6
const int daylightOffset_sec = 0;

// ================= Weather =================
// Dhaka location
String weatherURL = "http://api.open-meteo.com/v1/forecast?latitude=23.8103&longitude=90.4125&current=temperature_2m,weather_code&timezone=Asia%2FDhaka";

String weatherText = "Loading";
float temperature = 0.0;

unsigned long lastWeatherUpdate = 0;
const unsigned long weatherInterval = 600000; // 10 min

// ================= Weather Decode =================
String getWeatherDescription(int code) {
  if (code == 0) return "Clear";
  if (code == 1 || code == 2 || code == 3) return "Cloudy";
  if (code == 45 || code == 48) return "Fog";
  if (code == 51 || code == 53 || code == 55) return "Drizzle";
  if (code == 61 || code == 63 || code == 65) return "Rain";
  if (code == 66 || code == 67) return "Frz Rain";
  if (code == 71 || code == 73 || code == 75) return "Snow";
  if (code == 80 || code == 81 || code == 82) return "Shower";
  if (code == 95) return "Thunder";
  if (code == 96 || code == 99) return "Storm";
  return "Unknown";
}

// ================= Boot Screen =================
void showBootScreen() {
  display.clearDisplay();
  display.setTextColor(WHITE);

  display.setTextSize(2);
  display.setCursor(18, 18);
  display.println("GATRIX");

  display.setTextSize(1);
  display.setCursor(22, 45);
  display.println("Starting...");

  display.display();
  delay(2000);
}

// ================= WiFi Connect =================
void connectWiFi() {
  WiFi.begin(ssid, password);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 5);
  display.println("Connecting WiFi...");
  display.display();

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 30) {
    delay(500);
    retry++;
  }

  display.clearDisplay();
  display.setCursor(0, 5);

  if (WiFi.status() == WL_CONNECTED) {
    display.println("WiFi Connected");
    display.setCursor(0, 20);
    display.println(WiFi.localIP());
  } else {
    display.println("WiFi Failed");
  }

  display.display();
  delay(1500);
}

// ================= Weather Fetch =================
void fetchWeather() {
  if (WiFi.status() != WL_CONNECTED) {
    weatherText = "No WiFi";
    return;
  }

  HTTPClient http;
  http.begin(weatherURL);

  int httpCode = http.GET();

  if (httpCode > 0) {
    String payload = http.getString();

    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      temperature = doc["current"]["temperature_2m"] | 0.0;
      int weatherCode = doc["current"]["weather_code"] | -1;
      weatherText = getWeatherDescription(weatherCode);
    } else {
      weatherText = "JSON Error";
    }
  } else {
    weatherText = "HTTP Error";
  }

  http.end();
}

// ================= Main Display =================
void drawMainScreen() {
  struct tm timeinfo;
  bool timeOK = getLocalTime(&timeinfo);

  display.clearDisplay();
  display.setTextColor(WHITE);

  // Time
  display.setTextSize(2);
  display.setCursor(0, 0);
  if (timeOK) {
    char timeStr[10];
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);
    display.println(timeStr);
  } else {
    display.println("No Time");
  }

  // Date
  display.setTextSize(1);
  display.setCursor(0, 22);
  if (timeOK) {
    char dateStr[20];
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", &timeinfo);
    display.println(dateStr);
  } else {
    display.println("Date Error");
  }

  // Day
  display.setCursor(0, 32);
  if (timeOK) {
    char dayStr[12];
    strftime(dayStr, sizeof(dayStr), "%A", &timeinfo);
    display.println(dayStr);
  } else {
    display.println("Day Error");
  }

  // Temperature
  display.setCursor(0, 44);
  display.print("Temp:");
  display.print(temperature, 1);
  display.print(" C");

  // Weather
  display.setCursor(0, 54);
  display.print("W:");
  display.print(weatherText);

  display.display();
}

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found at 0x3C");
    while (true);
  }

  showBootScreen();

  connectWiFi();

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  fetchWeather();
  lastWeatherUpdate = millis();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (millis() - lastWeatherUpdate > weatherInterval) {
    fetchWeather();
    lastWeatherUpdate = millis();
  }

  drawMainScreen();
  delay(1000);
}
