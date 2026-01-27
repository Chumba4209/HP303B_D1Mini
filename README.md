# Step by step demonstration of the HP303B + MongoDB project

This project demonstrates how to read temperature and pressure data from an HP303B barometric pressure sensor using an ESP8266 D1 Mini, display the data on an OLED screen, and send it to a Flask server that stores the data in MongoDB.

---

## Project Overview

System flow:

HP303B Sensor → ESP8266 D1 Mini → OLED Display → Flask API → MongoDB

- The ESP8266 reads temperature and pressure data at regular intervals
- Data is displayed locally on an OLED screen
- Data is sent as JSON to a Flask REST API
- Flask stores the data with timestamps in MongoDB

---

## Hardware Requirements

- ESP8266 D1 Mini
- HP303B Barometric Pressure Sensor
- 0.96" OLED Display (SSD1306, I2C)
- Carenuity's triple adapter
- Jumper wires (if you do not have the triple adapter)
- USB cable

---

## I2C Connections (D1 Mini)

With Triple Adapter:
All devices share the same SDA and SCL lines.

Without Triple Adapter:

| Device | SDA | SCL |
|------|----|----|
| HP303B | D2 | D1 |
| OLED   | D2 | D1 |

---

## Software Requirements

### 1. Install VS Code

Download and install Visual Studio Code:
https://code.visualstudio.com/

---

### 2. Install PlatformIO

1. Open VS Code
2. Go to Extensions (Ctrl + Shift + X)
3. Search for PlatformIO IDE
4. Click Install
5. Restart VS Code

---

## ESP8266 Setup (C++ / PlatformIO)

### 3. Create a New PlatformIO Project

1. Open VS Code
2. Click the PlatformIO icon and select New Project
3. Fill in the following details:

   - Project Name: HP303B_D1Mini
   - Board: LOLIN D1 Mini
   - Framework: Arduino

4. Click Finish

PlatformIO will create the project structure automatically.

---

### 4. Install Required Libraries

Option 1: Open platformio.ini and add:

lib_deps =
LOLIN_HP303B
adafruit/Adafruit SSD1306
adafruit/Adafruit GFX Library

PlatformIO will download the libraries automatically.

Option 2:
Open Libraries in PlatformIO, search for:
- LOLIN HP303B
- Adafruit SSD1306
- Adafruit GFX Library

Add them to the HP303B_D1Mini project.

---

### 5. Add the ESP8266 Code

1. Open src/main.cpp
2. Paste the ESP8266 HP303B code
3. Update the following values:

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverURL = "http://<SERVER_IP>:5000/api/hp303b";

Replace <SERVER_IP> with the IP address of the computer running the Flask server.

---

### 6. Upload the Code

1. Connect the D1 Mini to your computer using a USB cable
2. Click the Upload button in PlatformIO
3. Open the Serial Monitor to verify sensor output

---

## Flask Server Setup (Python)

### 7. Install Python

Download Python 3 from:
https://www.python.org/downloads/

Make sure "Add Python to PATH" is checked during installation.

---

### 8. Install Required Python Packages

Open a terminal and run:

pip install flask pymongo

---

### 9. Install MongoDB

Download and install MongoDB Community Server:
https://www.mongodb.com/try/download/community

You can follow this tutorial for MongoDB installation and setup:
https://youtu.be/KYIOJrE3zjk

Ensure MongoDB is running on:

localhost:27017

---

### 10. Run the Flask Server

1. Navigate to the Flask server file
2. Run:

python hp303b_server.py

The server will start on:

http://0.0.0.0:5000

---

## API Endpoints

| Endpoint      | Method | Description                    |
|--------------|--------|--------------------------------|
| /api/hp303b  | POST   | Store HP303B sensor data       |
| /api/sensor  | GET    | Retrieve stored sensor data    |

---

## Example JSON Payload

{
"temperature": 26.4,
"pressure": 100845
}

---

## Forking and Cloning This Project

### Fork the Repository

1. Go to the GitHub repository
2. Click Fork (top-right corner)
3. This creates your own copy of the project

---

### Clone the Project (Open in VS Code)

Option 1:
Open VS Code, press Ctrl + Shift + N, click Clone Git Repository, and select the repository.

PlatformIO will automatically download all required libraries.

Option 2:

git clone https://github.com/YOUR_USERNAME/HP303B_D1Mini.git
cd HP303B_D1Mini
code .

---

## Git Workflow (Quick Reference)

git add .
git commit -m "Describe your change"
git push

---

## Notes and Tips

- HP303B supports high-precision pressure measurements using oversampling
- Higher oversampling improves accuracy but increases measurement time
- ESP8266 and Flask server must be on the same network
- MongoDB must be running before starting the Flask server
- Use the Serial Monitor for debugging
- Enabling auto-save in VS Code is recommended

