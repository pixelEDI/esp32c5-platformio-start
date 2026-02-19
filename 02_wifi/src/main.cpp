/*
       _          _          _ _
 _ __ (_)_  _____| | ___  __| (_)
| '_ \| \ \/ / _ \ |/ _ \/ _` | |
| |_) | |>  <  __/ |  __/ (_| | |
| .__/|_/_/\_\___|_|\___|\__,_|_|
|_|

https://links.pixeledi.eu
ESP32C5 mit PlatfomrIO | 02.2026

Example adapted from: https://wiki.seeedstudio.com/xiao_esp32c5_with_platformio/

*/

#include "secret.h"
#include <Arduino.h>
#include <WiFi.h>

unsigned long lastPrint = 0;
const unsigned long interval = 5000;

void print_wifi_settings() {

  unsigned long now = millis();

  if (now - lastPrint >= interval) {
    lastPrint = now;

    Serial.print("IPv4 Address:   ");
    Serial.println(WiFi.localIP());

    long rssi = WiFi.RSSI();
    Serial.print("Signal (RSSI):  ");
    Serial.print(rssi);
    Serial.println(" dBm");

    Serial.print("Signal Quality: ");
    if (rssi > -50)
      Serial.println("Excellent");
    else if (rssi > -60)
      Serial.println("Good");
    else if (rssi > -70)
      Serial.println("Fair");
    else if (rssi > -80)
      Serial.println("Weak");
    else
      Serial.println("Unstable/Very Poor");

    Serial.print("MAC Address:    ");
    Serial.println(WiFi.macAddress());

    Serial.print("Gateway IP:     ");
    Serial.println(WiFi.gatewayIP());

    int ch = WiFi.channel();
    Serial.print("Channel: ");
    Serial.println(ch);

    if (ch <= 13) {
      Serial.println("Band: 2.4 GHz");
    } else {
      Serial.println("Band: 5 GHz");
    }
  }
}

void setup() {

  Serial.begin(115200);
  delay(2000);

  WiFi.mode(WIFI_STA);

  Serial.printf("Connecting to %s\n", ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi Connection Lost! Reconnecting...");
    WiFi.disconnect();
    WiFi.reconnect();
    delay(5000);
  }

  print_wifi_settings();
}
