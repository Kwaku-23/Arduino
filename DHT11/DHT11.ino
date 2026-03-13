#include "DHT.h"
#define Type DHT11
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

}

void loop() {
  humidity=HT.readHumidity();
  tempC=HT.readTemperature();
  tempF=HT.readTemperature(true);

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" Temperature C ");
  Serial.print(tempC);
  Serial.print(" C ");
  Serial.println(tempF);
  
  delay(dt);

}
