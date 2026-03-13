int Num;
int buzz=6;
int wait=1000;
String mess="Enter Here:";
void setup() {
  pinMode(buzz,OUTPUT);
  Serial.begin(9600);

}

void loop() {
  Serial.println(mess);
  while(Serial.available()==0){
    
  }
Num=Serial.parseInt();
if (Num>10){
  digitalWrite(buzz,HIGH);
  delay(wait);
  digitalWrite(buzz,LOW);
  delay(wait);

}
  
  

}


//Using Potentiometer
//int potVal;
//int buzz=13;
//int wait=1000;
//int potPin=A3;
//void setup(){
//  Serial.begin(9600);
//  pinMode(buzz,OUTPUT);
//  pinMode(potPin,INPUT);
//  
//}
//
//void loop(){
//  Serial.println(potVal);
//  delay(wait);
//  potVal=analogRead(potPin);
//  while(potVal>1000){
//    digitalWrite(buzz,HIGH);
//    potVal=analogRead(potPin);
//    Serial.println(potVal);
//    
//  }
//digitalWrite(buzz,LOW);
//  
//}
