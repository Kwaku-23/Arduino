//sound sensor
int sound=7;
// Declare each LED pin
const int led1 = 2;
const int led2 = 3;
const int led3 = 4;
const int led4 = 5;
const int led5 = 6;

const unsigned long delayTime = 300; //delay in milliseconds (0.3 seconds)

void setup() {
  // Set each LED pin as OUTPUT
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(led5, OUTPUT);
  pinMode(sound,INPUT);
}

void loop() {
  int soundVal=digitalRead(sound);
  // Chaser pattern: LEDs turn on sequentially from first to last
  if(soundVal==0){
    digitalWrite(led1, HIGH);
  delay(delayTime);
  digitalWrite(led1, LOW);

  digitalWrite(led2, HIGH);
  delay(delayTime);
  digitalWrite(led2, LOW);

  digitalWrite(led3, HIGH);
  delay(delayTime);
  digitalWrite(led3, LOW);

  digitalWrite(led4, HIGH);
  delay(delayTime);
  digitalWrite(led4, LOW);

  digitalWrite(led5, HIGH);
  delay(delayTime);
  digitalWrite(led5, LOW);

  //Reverse chaser pattern
  
  digitalWrite(led4, HIGH);
  delay(delayTime);
  digitalWrite(led4, LOW);

  digitalWrite(led3, HIGH);
  delay(delayTime);
  digitalWrite(led3, LOW);

  digitalWrite(led2, HIGH);
  delay(delayTime);
  digitalWrite(led2, LOW);

  digitalWrite(led1, HIGH);
  delay(delayTime);
  digitalWrite(led1, LOW);
  
  }
  else{
    digitalWrite(led1,LOW);
    digitalWrite(led2,LOW);
    digitalWrite(led3,LOW);
    digitalWrite(led4,LOW);
    digitalWrite(led5,LOW); 
   
  }
}
