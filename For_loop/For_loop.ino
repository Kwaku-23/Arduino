int rPin =7;
int yPin =12;
int wait=400;
int yblink=3;
int rblink=5;
int j;

void setup() {
  pinMode(rPin,OUTPUT);
  pinMode(yPin,OUTPUT);
  Serial.begin(9600);

}

void loop() {
  for(j=1;j<=yblink;j=j+1){
  digitalWrite(yPin,HIGH);
  delay(wait);
  digitalWrite(yPin,LOW);
  delay(wait);
  }

  for(j=1;j<=rblink;j=j+1){
  digitalWrite(rPin,HIGH);
  delay(wait);
  digitalWrite(rPin,LOW);
  delay(wait);
  }
  
}
