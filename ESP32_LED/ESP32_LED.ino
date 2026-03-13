#define BLYNK_TEMPLATE_ID "TMPL2ZqDKJ2-3"
#define BLYNK_TEMPLATE_NAME "LED Control"
#define BLYNK_AUTH_TOKEN "UQ0jEsxgzIh80cEPpGabBiTJqdxIOZ7t"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "KAY";       // Replace with your WiFi
char pass[] = "Asante233";       // Replace with your password

const int ledPin = 2;    // Built-in LED on most ESP32 boards

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  
  // Turn off LED initially
  digitalWrite(ledPin, LOW);
  
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  Serial.println("Connecting to Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  
  // Wait for Blynk connection with timeout
  int attempts = 0;
  while (!Blynk.connected() && attempts < 100) {
    delay(100);
    Serial.print(".");
    attempts++;
  }
  
  if (Blynk.connected()) {
    Serial.println("\nConnected to Blynk successfully!");
  } else {
    Serial.println("\nFailed to connect to Blynk");
  }
}

// Button from Blynk App (V0)
BLYNK_WRITE(V0) {
  int value = param.asInt();         // 0 or 1 from the button
  digitalWrite(ledPin, value);       // Turn LED ON or OFF
  
  // Debug output
  Serial.print("Button pressed: ");
  Serial.println(value ? "ON" : "OFF");
  
  // Send feedback to Blynk (optional)
  Blynk.virtualWrite(V0, value);
}

// Optional: Send LED status to Blynk every few seconds
BLYNK_CONNECTED() {
  // This function is called when Blynk is connected
  Serial.println("Blynk Connected - Ready to receive commands!");
  
  // Sync virtual pins
  Blynk.syncVirtual(V0);
}

void loop() {
  if (Blynk.connected()) {
    Blynk.run();
  } else {
    // Try to reconnect if disconnected
    Serial.println("Blynk disconnected, attempting to reconnect...");
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
    delay(5000);
  }
}