#include <WiFi.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <DHT.h>

// === WiFi credentials ===
const char* ssid = "KAY";
const char* password = "Asante236";

// === Web server ===
WiFiServer server(80);
String header;

// === OLED setup (SH1106, I2C) ===
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// === DHT11 setup ===
#define DHTPIN 4        
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// === L298N Fan control pins ===
#define IN1 18
#define IN2 19
#define ENA 5   // No PWM, just ON/OFF

#define TEMP_THRESHOLD 30.0  

bool fanManual = false;  // manual override
bool fanState = false;   // current fan state

void setup() {
  Serial.begin(115200);
  dht.begin();
  u8g2.begin();
  u8g2.setContrast(255); // max brightness for clear display

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  // Connect WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void controlFan(bool state) {
  if (state) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(ENA, HIGH);  // Fan ON
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(ENA, LOW);   // Fan OFF
  }
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT11!");
    return;
  }

  // === FAN CONTROL ===
  if (fanManual) {
    controlFan(fanState);
  } else {
    if (t > TEMP_THRESHOLD) {
      fanState = true;
      controlFan(true);
    } else {
      fanState = false;
      controlFan(false);
    }
  }

  // Print to Serial
  Serial.printf("Temp: %.1f °C, Humidity: %.1f%%, Fan: %s\n", t, h, fanState ? "ON" : "OFF");

  // === OLED Display ===
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB14_tr);  // Bigger readable font

  char tempStr[20], humStr[20], fanStr[20];
  sprintf(tempStr, "Temp: %.1f C", t);
  sprintf(humStr, "Hum: %.1f %%", h);
  sprintf(fanStr, "Fan: %s", fanState ? "ON" : "OFF");

  u8g2.drawStr(0, 16, tempStr);
  u8g2.drawStr(0, 36, humStr);
  u8g2.drawStr(0, 56, fanStr);
  u8g2.sendBuffer();

  // === Web Server Handling ===
  WiFiClient client = server.available();
  if (client) {
    client.setTimeout(2000);  // prevent blocking
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        header += c;

        if (c == '\n') {
          // End of HTTP request
          if (header.indexOf("GET /fan/on") >= 0) {
            fanManual = true;
            fanState = true;
          } else if (header.indexOf("GET /fan/off") >= 0) {
            fanManual = true;
            fanState = false;
          } else if (header.indexOf("GET /fan/auto") >= 0) {
            fanManual = false;
          }

          // === HTML PAGE ===
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println("Connection: close");
          client.println();

          client.println("<!DOCTYPE html><html>");
          client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
          client.println("<style>body{font-family:Arial;text-align:center;} button{padding:15px;font-size:18px;}</style>");
          client.println("</head><body>");
          client.println("<h2> Group 10 Fan Controller</h2>");
          client.printf("<p>Temperature: %.1f &deg;C</p>", t);
          client.printf("<p>Humidity: %.1f %%</p>", h);
          client.printf("<p>Fan State: <b>%s</b></p>", fanState ? "ON" : "OFF");

          // Buttons
          client.println("<p><a href=\"/fan/on\"><button>Turn Fan ON</button></a></p>");
          client.println("<p><a href=\"/fan/off\"><button>Turn Fan OFF</button></a></p>");
          client.println("<p><a href=\"/fan/auto\"><button>Auto Mode</button></a></p>");

          client.println("</body></html>");

          // End response
          client.println();
          client.flush();   // ensure data sent
          break;
        }
      }
    }
    header = "";
    client.stop();  // close client properly
  }

  delay(2000);
}

