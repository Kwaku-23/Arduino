#include <Wire.h>
#include <U8g2lib.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>
#include <ESP32Servo.h>   // ✅ Correct library for ESP32

// ==== OLED SETTINGS ====
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// ==== SERVO SETTINGS ====
Servo myServo;
#define SERVO_PIN 15   // Connect servo signal pin here

// ==== MQ-3 Alcohol Sensor ====
#define MQ3_PIN 34     // Analog pin for MQ-3 output
int alcoholThreshold = 1500;  // Adjust sensitivity (0–4095)

// ==== LEDs & Buzzer ====
#define GREEN_LED 26
#define RED_LED 27
#define BUZZER 25

// ==== GPS (not used but included) ====
HardwareSerial gpsSerial(1);
TinyGPSPlus gps;

void setup() {
  Serial.begin(115200);

  // OLED
  u8g2.begin();

  // Servo
  myServo.attach(SERVO_PIN);

  // LEDs & Buzzer
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // GPS setup (connected but not used yet)
  gpsSerial.begin(9600, SERIAL_8N1, 4, 2); // RX=4, TX=2
}

void loop() {
  int sensorValue = analogRead(MQ3_PIN);
  Serial.print("Alcohol Sensor Value: ");
  Serial.println(sensorValue);

  if (sensorValue > alcoholThreshold) {
    // 🚨 Alcohol detected
    myServo.write(90); // Stop servo (or hold position)

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    // OLED Display
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 20, "ALCOHOL DETECTED!");
    u8g2.sendBuffer();
  } else {
    // ✅ No alcohol
    myServo.write(0);  // Keep servo rotating (change angle as needed)

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

    // OLED Display
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 20, "SAFE - No Alcohol");
    u8g2.sendBuffer();
  }

  delay(500);  // small delay for stability
}
