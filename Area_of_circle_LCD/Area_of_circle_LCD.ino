float rad;
int dt=5000;
float ans;
float pi=3.142;
#include<LiquidCrystal.h>
LiquidCrystal lcd(7,8,9,10,11,12);
void setup() {
Serial.begin(9600);
lcd.begin(16,2);

}

void loop() {
  lcd.setCursor(0,0);
  lcd.print("Input your radius");
  while(Serial.available()==0){
    
  }
  rad=Serial.parseFloat();
  lcd.clear();

  lcd.setCursor(0,0);
  ans= rad*rad*pi;
  lcd.print("Area of the circle is ");
  lcd.setCursor(0,1);
  lcd.print(ans);
  delay(dt);
  lcd.clear();
}
