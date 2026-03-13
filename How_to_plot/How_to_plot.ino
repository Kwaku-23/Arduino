float sinVal;
float cosVal;
float j;
float parab;
float parab2;
void setup() {
  
Serial.begin(9600);
}

void loop() {
//  for(j=0;j<=2*3.14159265;j=j+0.01){
//    sinVal=sin(j);
//    cosVal=cos(j);
//    Serial.println(sinVal);
//    Serial.print(",");
//    Serial.print(cosVal);
//    
// }
for(j=-4;j<=4;j=j+.01){
  parab=j*j;
  parab2=-(j*j);
  Serial.print(parab);
  Serial.print(",");
  Serial.print(parab2);
  
}
}
