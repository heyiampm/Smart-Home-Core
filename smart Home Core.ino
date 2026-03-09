#include <Wire.h> 
#include <LiquidCrystal_I2C.h> // LCD 

LiquidCrystal_I2C lcd(0x27, 16, 2); 
int fanPin = 3;
int lightPin = 4;
char data;

void setup() {
  Serial.begin(9600);
  pinMode(fanPin, OUTPUT);
  pinMode(lightPin, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
}

void loop() {
  if(Serial.available() > 0) {
    data = Serial.read();
    
    if(data == '1') { // fan on 
      digitalWrite(fanPin, HIGH);
      updateDisplay("Fan: ON", 0);
    } 
    else if(data == '2') { // fan off
      digitalWrite(fanPin, LOW);
      updateDisplay("Fan: OFF", 0);
    }
    else if(data == '3') { // light on
      digitalWrite(lightPin, HIGH);
      updateDisplay("Light: ON", 1);
    }
    else if(data == '4') { // light off
      digitalWrite(lightPin, LOW);
      updateDisplay("Light: OFF", 1);
    }
  }
}

void updateDisplay(String msg, int row) {
  lcd.setCursor(0, row);
  lcd.print("                "); 
  lcd.setCursor(0, row);
  lcd.print(msg);
}