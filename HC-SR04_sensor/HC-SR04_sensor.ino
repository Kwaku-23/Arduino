#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change address (0x27 or 0x3F) if needed
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define TRIG_PIN 9
#define ECHO_PIN 10

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  lcd.setCursor(0, 0);
  lcd.print("Ultrasonic Test");
  delay(2000);
  lcd.clear();
}

void loop() {
  long duration;
  float distance;

  // Send trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo pulse
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert to distance (cm)
  distance = (duration / 2.0) / 29.1;

  // Print to serial
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Distance:     ");
  lcd.setCursor(10, 0);
  lcd.print(distance, 1);
  lcd.print("cm");

  delay(500);
}
