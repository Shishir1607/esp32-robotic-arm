/*
 * ESP32 robotic arm, controlled from a web page over the board's own Wi-Fi.
 *
 * Five servos, each with a slider and +/- buttons.
 * Connect to the access point below and open http://192.168.4.1
 */

#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

#include "page.h"

// Change the password before use (at least 8 characters).
const char *AP_SSID = "Robotic-Arm-Control";
const char *AP_PASSWORD = "change-me-123";

const int MIN_ANGLE = 0;
const int MAX_ANGLE = 180;
const int HOME_ANGLE = 90;

struct Joint {
  const char *name;  // must match the names used in page.h
  int pin;
  Servo servo;
};

Joint joints[] = {
  {"base", 13},
  {"shoulder", 12},
  {"elbow", 14},
  {"wrist", 27},
  {"gripper", 26},
};

WebServer server(80);

void handleRoot() {
  server.send_P(200, "text/html", HTML_PAGE);
}

// GET /update?servo=<name>&value=<angle>
void handleUpdate() {
  if (!server.hasArg("servo") || !server.hasArg("value")) {
    server.send(400, "text/plain", "Missing servo or value");
    return;
  }

  String name = server.arg("servo");
  int angle = constrain(server.arg("value").toInt(), MIN_ANGLE, MAX_ANGLE);

  for (Joint &joint : joints) {
    if (name == joint.name) {
      joint.servo.write(angle);
      Serial.printf("%s -> %d\n", joint.name, angle);
      server.send(200, "text/plain", "OK");
      return;
    }
  }

  server.send(400, "text/plain", "Unknown servo");
}

void setup() {
  Serial.begin(115200);

  for (int timer = 0; timer < 4; timer++) {
    ESP32PWM::allocateTimer(timer);
  }

  for (Joint &joint : joints) {
    joint.servo.attach(joint.pin);
    joint.servo.write(HOME_ANGLE);
  }

  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.print("Connect to \"");
  Serial.print(AP_SSID);
  Serial.print("\" and open http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/update", HTTP_GET, handleUpdate);
  server.begin();
}

void loop() {
  server.handleClient();
}
