#include <Arduino.h>
// PIR Motion Sensor with LED example

#define timeSeconds 10


const int led = 4;
const int motionSensor = 27;


unsigned long now = millis();
unsigned long lastTrigger = 0;
boolean startTimer = false;
boolean motion = false;


void IRAM_ATTR detectsMovement() {
  digitalWrite(led, HIGH);
  startTimer = true;
  lastTrigger = millis();
}

void setup() {
  
  Serial.begin(9600);
  
  
  pinMode(motionSensor, INPUT_PULLUP);
 
  attachInterrupt(digitalPinToInterrupt(motionSensor), detectsMovement, RISING);

  
  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);
}

void loop() {
 
  now = millis();
  if((digitalRead(led) == HIGH) && (motion == false)) {
    Serial.println("MOTION DETECTED!!!");
    motion = true;
  }
  
  if(startTimer && (now - lastTrigger > (timeSeconds*1000))) {
    Serial.println("Motion stopped...");
    digitalWrite(led, LOW);
    startTimer = false;
    motion = false;
  }
}