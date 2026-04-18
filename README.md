# ESP32 OLED Weather Clock

This project is an ESP32-based smart display system that shows real-time clock, date, day, and live weather information for Dhaka on a 128x64 OLED display.

## Features

* Real-time clock using NTP
* Date and day display
* Live weather update from Open-Meteo API
* Temperature display
* Weather condition display
* OLED boot screen
* WiFi auto reconnect system

## Hardware Required

* ESP32 Dev Board
* OLED Display (SSD1306, 128x64, I2C)
* Jumper wires
* USB cable
* Breadboard (optional)

## OLED Pin Connection

| OLED Pin | ESP32 Pin |
| -------- | --------- |
| VCC      | 3.3V      |
| GND      | GND       |
| SDA      | GPIO 21   |
| SCL      | GPIO 22   |

The code uses:

```cpp
Wire.begin(21, 22);
```

So the I2C connection is:

* SDA → GPIO 21
* SCL → GPIO 22

## Required Libraries

Install these libraries from Arduino IDE Library Manager:

* WiFi.h (built-in with ESP32 board package)
* Wire.h
* HTTPClient.h
* ArduinoJson
* Adafruit GFX Library
* Adafruit SSD1306
* time.h

## WiFi Setup

Set your WiFi name and password in the code:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

Replace:

* `YOUR_WIFI_NAME` with your router or hotspot name
* `YOUR_WIFI_PASSWORD` with your WiFi password

## Important Note About WiFi

ESP32 supports only **2.4GHz WiFi**.

It does **not support 5GHz WiFi**.

If your WiFi is 5G only, the ESP32 may fail to connect.

### Solution

* Use a 2.4GHz WiFi network
* Or enable 2.4GHz from your router settings
* Or use a mobile hotspot that supports 2.4GHz

## Time Configuration

This project uses NTP server to get internet time.

```cpp
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 6 * 3600;
const int daylightOffset_sec = 0;
```

Bangladesh timezone is GMT+6, so this offset is used.

## Weather API

This project uses the Open-Meteo API.

Location used:

* Dhaka, Bangladesh
* Latitude: 23.8103
* Longitude: 90.4125

The API provides:

* Current temperature
* Weather code

The weather code is converted into readable text such as:

* Clear
* Cloudy
* Rain
* Fog
* Thunder

## How the Project Works

1. ESP32 powers on
2. OLED initializes
3. Boot screen shows "GATRIX"
4. ESP32 connects to WiFi
5. Time syncs from NTP server
6. Weather data is fetched from Open-Meteo
7. OLED displays:

   * Time
   * Date
   * Day
   * Temperature
   * Weather
8. Display refreshes every 1 second
9. Weather updates every 10 minutes

## Display Output

The OLED shows:

* Time in HH:MM:SS format
* Date in DD-MM-YYYY format
* Day name
* Temperature in Celsius
* Weather condition text

## Upload Process

1. Open Arduino IDE
2. Install ESP32 board package
3. Install required libraries
4. Connect ESP32 with USB cable
5. Select board: **ESP32 Dev Module**
6. Select the correct COM port
7. Paste the code
8. Upload the project

## File Structure

```text
ESP32-OLED-Weather-Clock/
├── README.md
├── ESP32_OLED_Weather_Clock.ino
├── images/
│   ├── oled-preview.jpg
│   └── circuit-diagram.png
└── libraries.txt
```

## Known Issues

* ESP32 cannot connect to 5GHz WiFi
* If internet is not available, time and weather may fail
* If WiFi disconnects, weather update will stop until reconnect
* If OLED address is different from `0x3C`, display may not work

## Security Warning

Do not upload your real WiFi name and password publicly to GitHub.

Use placeholders like this:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

## Future Improvements

* Add weather icons
* Add humidity
* Add city selection
* Add better UI design
* Add WiFi signal strength
* Add indoor temperature sensor

## Author

**GalibDev**

## Project Type

ESP32 IoT Project / OLED Weather Clock

If you like this project, give it a star on GitHub.
