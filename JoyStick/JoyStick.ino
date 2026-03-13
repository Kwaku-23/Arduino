int Xpin=A1;
int Ypin=A0;
int Spin=12;
int Xval;
int Yval;
int Sval;
int dt=1000;
void setup() {
  Serial.begin(9600);
  pinMode(Xpin,INPUT);
  pinMode(Ypin,INPUT);
  pinMode(Spin,INPUT);
  digitalWrite(Spin,HIGH);
}

void loop() {
  Xval=analogRead(Xpin);
  Yval=analogRead(Ypin);
  Sval=digitalRead(Spin);
  delay(dt);
  Serial.print(" X value = ");
  Serial.print(Xval);
  Serial.print(" Y value = ");
  Serial.print(Yval);
  Serial.print(" Switch value = ");
  Serial.println(Sval);
}
