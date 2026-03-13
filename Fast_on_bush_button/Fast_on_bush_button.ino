int bPin=7;
int bVal;
int dt=500;
void setup() {
  pinMode(bPin,INPUT);
  digitalWrite(bPin,HIGH);
  Serial.begin(9600);

}

void loop() {
  bVal=digitalRead(bPin);
  Serial.print("Your button is: ");
  Serial.println(bVal);
  delay(dt);  

}
