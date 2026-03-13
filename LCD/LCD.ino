#include <LiquidCrystal.h>
int rs=7;
int en=8;
int d4=9;
int d5=10;
int d6=11;
int d7=12;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);
int dt=1000;
void setup() {
  lcd.begin(16,2);

}


void loop() {
  lcd.setCursor(0,0);
  lcd.print("Hello KAY");
//  delay(dt);
  lcd.setCursor(0,1);
  lcd.print("my name is Kwaku");
  delay(dt);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Counting");
  for(int j=1;j<=10;j =j+1){
    lcd.setCursor(0,1);
    lcd.print(j);
    delay(dt);
  }
  lcd.clear();

}

////#include <LiquidCrystal.h>
////int rs = 7;
////int en = 8;
////int d4 = 9;
////int d5 = 10;
////int d6 = 11;
////int d7 = 12;
////float Num1;
////float Num2;
////String Operator;
////String mess = "Enter your first number";
////String mess2 = "Enter your second number";
////float result;
////
////LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
////
////void setup() {
////  lcd.begin(16, 2);
////  Serial.begin(9600);
////}
////
////void loop() {
////  // Ask for the first number
////  lcd.setCursor(0, 0);
////  lcd.print(mess);
////  while (Serial.available() == 0) {
////    // Wait for input
////  }
////  Num1 = Serial.parseFloat();  // Read the first number
////  Serial.flush();              // Clear any leftover characters
////  lcd.clear();
////
////  // Ask for the second number
////  lcd.setCursor(0, 0);
////  lcd.print(mess2);
////  while (Serial.available() == 0) {
////    // Wait for input
////  }
////  Num2 = Serial.parseFloat();  // Read the second number
////  Serial.flush();              // Clear any leftover characters
////  lcd.clear();
////
////  // Ask for the operator
////  lcd.setCursor(0, 0);
////  lcd.print("Select Operator");
////  while (Serial.available() == 0) {
////    // Wait for input
////  }
////  Operator = Serial.readString(); // Read the operator
////  Operator.trim();                // Remove any extra characters
////  lcd.clear();
////
////  // Perform the calculation
////  if (Operator == "+") {
////    result = Num1 + Num2;
////  } else if (Operator == "-") {
////    result = Num1 - Num2;
////  } else if (Operator == "*") {
////    result = Num1 * Num2;
////  } else if (Operator == "/") {
////    if (Num2 != 0) {
////      result = Num1 / Num2;
////    } else {
////      lcd.print("Error: Divide by 0");
////      delay(2000);
////      lcd.clear();
////      return;
////    }
////  } else {
////    lcd.print("Invalid Operator");
////    delay(2000);
////    lcd.clear();
////    return;
////  }
////
////  // Display the result
////  lcd.setCursor(0, 0);
////  lcd.print(Num1);
////  lcd.print(Operator);
////  lcd.print(Num2);
////  lcd.print(" = ");
////  lcd.print(result);
////  lcd.setCursor(0, 1);
////  lcd.print("Thank you");
////  delay(5000);
////  lcd.clear();
////}
//
//
//#include <LiquidCrystal.h>
//int rs = 8;
//int en = 9;
//int d4 = 10;
//int d5 = 11;
//int d6 = 12;
//int d7 = 13;
//float Num1;
//float Num2;
//String Operator;
//String mess = "Enter your first number";
//String mess2 = "Enter your second number";
//float result;
//
//LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
//
//void setup() {
//  lcd.begin(16, 2);
//  Serial.begin(9600);
//}
//
//void loop() {
//  // Ask for the first number
//  lcd.setCursor(0, 0);
//  lcd.print(mess);
//  while (Serial.available() == 0) {
//    // Wait for input
//  }
//  String input1 = Serial.readStringUntil('\n'); // Read the input as a string
//  Num1 = input1.toFloat();                     // Convert to float
//  lcd.clear();
//
//  // Ask for the second number
//  lcd.setCursor(0, 0);
//  lcd.print(mess2);
//  while (Serial.available() == 0) {
//    // Wait for input
//  }
//  String input2 = Serial.readStringUntil('\n'); // Read the input as a string
//  Num2 = input2.toFloat();                     // Convert to float
//  lcd.clear();
//
//  // Ask for the operator
//  lcd.setCursor(0, 0);
//  lcd.print("Select Operator");
//  while (Serial.available() == 0) {
//    // Wait for input
//  }
//  Operator = Serial.readStringUntil('\n'); // Read the operator
//  Operator.trim();                         // Remove any extra characters
//  lcd.clear();
//
//  // Perform the calculation
//  if (Operator == "+") {
//    result = Num1 + Num2;
//  } else if (Operator == "-") {
//    result = Num1 - Num2;
//  } else if (Operator == "*") {
//    result = Num1 * Num2;
//  } else if (Operator == "/") {
//    if (Num2 != 0) {
//      result = Num1 / Num2;
//    } else {
//      lcd.print("Error: Divide by 0");
//      delay(2000);
//      lcd.clear();
//      return;
//    }
//  } 
//  else {
//    lcd.print("Invalid Operator");
//    delay(2000);
//    lcd.clear();
//    return;
//  }
//
//  // Display the result
//  lcd.setCursor(0, 0);
//  lcd.print(Num1);
//  lcd.print(Operator);
//  lcd.print(Num2);
//  lcd.print(" = ");
//  lcd.print(result);
//  lcd.setCursor(0, 1);
//  lcd.print("Thank you");
//  delay(5000);
//  lcd.clear();
//}
