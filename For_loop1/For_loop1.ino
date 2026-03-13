int j;
int wait=1000;

void setup() {
Serial.begin(9600);  

}

void loop() {
  for(j=10;j>=1;j-=1){
   Serial.println(j);
   delay(wait); 
  }
Serial.println("Finish");
}
