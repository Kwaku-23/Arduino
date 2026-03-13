
const int ledPin = 27;  


const int freq = 5000;
const int resolution = 8;
 
void setup(){
  
  ledcAttach(ledPin, freq, resolution);
  

}
 
void loop(){
  
  for(int dutyCycle = 0; dutyCycle <= 255; dutyCycle++){   
    
    ledcWrite(ledPin, dutyCycle);
    delay(15);
  }

  
  for(int dutyCycle = 255; dutyCycle >= 0; dutyCycle--){
    
    ledcWrite(ledPin, dutyCycle);   
    delay(15);
  }
}