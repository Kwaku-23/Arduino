int count=1;
int DL=1000;
int x =1;
int y=2;
int z=3;
void setup() {
Serial.begin(115200);

}

void loop() {
//   Serial.print(count);
//   Serial.println(" Mississipi");
// count+=1;

x=x+2;
y=y+5; 
z=z+5;
Serial.print(x);
Serial.print(",");
Serial.print(y);
Serial.print(",");
Serial.println(z);
delay(DL);
}
