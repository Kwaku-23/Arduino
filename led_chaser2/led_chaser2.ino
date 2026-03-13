int led1=2;
int led2=3;
int led3=4;
int led4=5;
int led5=6;
int led6=7;
int de=50;

//int leds[]={led1,led2,led3,led4,led5,led6};
void setup() {
  // for (int leds;leds<=5;leds++){
  //   print(leds);
  // }

pinMode(led1,OUTPUT);
pinMode(led2,OUTPUT);
pinMode(led3,OUTPUT);
pinMode(led4,OUTPUT);
pinMode(led5,OUTPUT);
pinMode(led6,OUTPUT);

}

void loop() {
  digitalWrite(led1,HIGH);
  delay(de);
  digitalWrite(led1,LOW);
  delay(de);
  digitalWrite(led2,HIGH);
  delay(de);
  digitalWrite(led2,LOW);
  delay(de);
  digitalWrite(led3,HIGH);
  delay(de);
  digitalWrite(led3,LOW);
  delay(de);
  digitalWrite(led4,HIGH);
  delay(de);
  digitalWrite(led4,LOW);
  delay(de);
  digitalWrite(led5,HIGH);
  delay(de);
  digitalWrite(led5,LOW);
  delay(de);
  digitalWrite(led5,HIGH);
  delay(de);
  digitalWrite(led6,HIGH);
  delay(de);
  

}
