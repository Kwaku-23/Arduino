//#include <Wire.h>
//
//void setup() {
//    Wire.begin();
//    Serial.begin(9600);
//    Serial.println("Scanning for I2C devices...");
//}
//
//void loop() {
//    byte error, address;
//    int devices = 0;
//    
//    for(address = 1; address < 127; address++) {
//        Wire.beginTransmission(address);
//        error = Wire.endTransmission();
//        
//        if (error == 0) {
//            Serial.print("I2C device found at 0x");
//            Serial.println(address, HEX);
//            devices++;
//        }
//    }
//    
//    if (devices == 0) Serial.println("No I2C devices found.");
//    delay(2000);
//}



#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change 0x27 to your LCD's I2C address if necessary
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
    lcd.init();         // Initialize LCD
    lcd.backlight();    // Turn on backlight
    lcd.setCursor(0, 0);
    lcd.print("Hello, World!");  // Print message on LCD
    lcd.setCursor(0, 1);
    lcd.print("I2C LCD Test");
}

void loop() {
    // No need to loop for static text
}
