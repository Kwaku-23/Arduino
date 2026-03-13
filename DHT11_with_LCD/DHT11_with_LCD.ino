#include "DHT.h"
#define Type DHT11
#include <LiquidCrystal.h>
int rs = 7;
int en = 8;
int d4 = 9;
int d5 = 10;
int d6 = 11;
int d7 = 12;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int sPin=2;
DHT HT(sPin,Type);
float humidity;
float tempC;
float tempF;
int setTime=1000;
int dt=10000;
void setup() {
  Serial.begin(9600);
  HT.begin();
  delay(setTime);
  lcd.begin(16,2);
}

void loop() {
  humidity=HT.readHumidity();
  tempC=HT.readTemperature();
  tempF=HT.readTemperature(true);
  lcd.setCursor(0,0);
  lcd.print("Humidity: ");
  lcd.print(humidity);
  lcd.setCursor(0,1);
  lcd.print(" Temperature C ");
  lcd.print(tempC);
//  Serial.print(" C ");
//  Serial.println(tempF);
  delay(dt);
  lcd.clear();
}
