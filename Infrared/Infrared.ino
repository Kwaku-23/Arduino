#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// ----- Wi-Fi -----
const char* ssid = "KAY";
const char* password = "Asante99#";

// ----- DHT11 -----
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ----- Dust Sensor -----
#define DUST_PIN 32  // OUT pin -> GPIO32 (ADC1)

// ----- Webserver -----
WebServer server(80);

// Function to get dust density
float getDustDensity() {
  int rawADC = analogRead(DUST_PIN);
  float voltage = rawADC * (3.3 / 4095.0); // ADC → voltage
  float dustDensity = (voltage - 0.9) * 1000.0 / 5.0; // µg/m³ approx
  if (dustDensity < 0) dustDensity = 0;
  return dustDensity;
}

// ---------- Serve main dashboard ----------
void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta charset="UTF-8">
    <title>Dust Project</title>
    <style>
      body { font-family: Arial, sans-serif; background: #f4f6f9; text-align: center; }
      h2 { color: #333; }
      .card {
        display: inline-block;
        background: white;
        padding: 20px;
        margin: 15px;
        border-radius: 12px;
        box-shadow: 0 4px 8px rgba(0,0,0,0.2);
        width: 200px;
      }
      .value { font-size: 2em; margin: 10px 0; }
      .status { font-weight: bold; font-size: 1.2em; }
      .ok { color: green; }
      .bad { color: red; }
    </style>
    <script>
      async function updateData() {
        let response = await fetch("/data");
        let data = await response.json();
        document.getElementById("temp").innerHTML = data.temp + " °C";
        document.getElementById("hum").innerHTML = data.hum + " %";
        document.getElementById("dust").innerHTML = data.dust + " µg/m³";
        document.getElementById("alert").innerHTML = data.quality;
        if (data.quality.includes("Poor")) {
          document.getElementById("alert").className = "status bad";
        } else {
          document.getElementById("alert").className = "status ok";
        }
      }
      setInterval(updateData, 5000); // refresh every 5s
      window.onload = updateData;
    </script>
  </head>
  <body>
    <h2>🌍 ESP32 Air Quality Dashboard</h2>
    <div class="card">
      <h3>Temperature</h3>
      <div id="temp" class="value">--</div>
    </div>
    <div class="card">
      <h3>Humidity</h3>
      <div id="hum" class="value">--</div>
    </div>
    <div class="card">
      <h3>Dust</h3>
      <div id="dust" class="value">--</div>
    </div>
    <h3 id="alert" class="status">Loading...</h3>
  </body>
  </html>
  )rawliteral";
  server.send(200, "text/html", html);
}

// ---------- Serve JSON data ----------
void handleData() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  float dust = getDustDensity();

  String quality;
  if (dust > 100) {
    quality = "⚠ Poor Air Quality!";
  } else {
    quality = "✅ Good Air Quality";
  }

  String json = "{";
  json += "\"temp\":" + String(temperature, 1) + ",";
  json += "\"hum\":" + String(humidity, 1) + ",";
  json += "\"dust\":" + String(dust, 1) + ",";
  json += "\"quality\":\"" + quality + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected! IP: " + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
}
