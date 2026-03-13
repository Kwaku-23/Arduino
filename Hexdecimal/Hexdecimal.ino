byte myByte=0;
int dt=500;
void setup() {
  Serial.begin(9600);

}

void loop() {
Serial.println(myByte,HEX);
myByte =myByte + 1;
delay(dt);

}
