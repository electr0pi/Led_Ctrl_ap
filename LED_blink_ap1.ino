#include <WiFi.h>

// Replace with your desired AP credentials
const char* ssid = "ESP32-LED-Control";
const char* password = "12345678";

// Set LED pin
const int ledPin = 2;

// HTML for control page
String htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
  <head>
    <title>ESP32 LED Control</title>
    <style>
      body { text-align: center; font-family: Arial; margin-top: 50px; }
      button { padding: 15px 30px; font-size: 20px; margin: 10px; }
    </style>
  </head>
  <body>
    <h1>ESP32 LED Control (Access Point Mode)</h1>
    <button onclick="location.href='/on'">Turn ON</button>
    <button onclick="location.href='/off'">Turn OFF</button>
  </body>
</html>
)rawliteral";

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // Ensure LED is off initially

  // Start AP
  WiFi.softAP(ssid, password);
  Serial.println("Access Point Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Start server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New Client Connected");
    String request = client.readStringUntil('\r');
    Serial.println("Request: " + request);
    client.flush();

    if (request.indexOf("/on") != -1) {
      digitalWrite(ledPin, HIGH);
    } else if (request.indexOf("/off") != -1) {
      digitalWrite(ledPin, LOW);
    }

    // Send response
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println();
    client.print(htmlPage);
    client.println();
    client.stop();
    Serial.println("Client Disconnected");
  }
}
