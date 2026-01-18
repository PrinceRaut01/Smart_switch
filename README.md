# ESP8266 Smart Relay Control with Captive Portal

This project creates a standalone Wi‑Fi controlled relay switch using an ESP8266. The device acts as a Wi‑Fi Access Point and hosts a captive portal so any connected device is automatically redirected to a modern web interface for relay control.

A large vertical toggle switch is displayed in the browser allowing ON/OFF control of a relay connected to pin D5 (active LOW). The interface also shows real‑time relay status with color feedback.

# Hardware Required

* ESP8266 (NodeMCU / Wemos D1 Mini)
* Relay Module (Active LOW)
* Jumper Wires
* 5V Supply (for relay if required)

# Pin Configuration

| Component | ESP8266 Pin |
| --------- | ----------- |
| Relay IN  | D5          |
| VCC       | 5V          |
| GND       | GND         |

# Features

* ESP8266 SoftAP mode (no router needed)
* Automatic captive portal redirection
* Large vertical animated web switch
* Relay status indicator (ON/OFF with color)
* Mobile-friendly responsive UI
* Simple REST endpoints (`/on`, `/off`)

# How It Works

1. ESP8266 starts its own Wi‑Fi network: **ESP_Switch**
2. DNS server redirects all URLs to the device (captive portal)
3. Web interface loads automatically after connection
4. Toggle switch sends requests to control relay
5. Relay is controlled using active‑LOW logic

# Libraries Used

Install via Arduino IDE:

* ESP8266WiFi
* ESP8266WebServer
* DNSServer

# Usage

1. Upload code to ESP8266
2. Connect phone/PC to Wi‑Fi: **ESP_Switch**
3. Portal opens automatically (or go to `192.168.4.1`)
4. Use the big switch to control the relay


# Applications

* Smart home switch
* IoT relay control
* Offline device controller
* Automation experiments

# Author

Prince Raut
