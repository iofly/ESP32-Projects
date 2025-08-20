///4 female to female connectors to drive the 16x4 display via I2C
//1: ESP32 pin D22 to I2C Serial Clock (SCL)
//2: ESP32 pin D21 to I2C Serial Data (SDA)
//3: ESP32 VIN to I2C VCC
//4: ESP32 GND to I2C GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set the LCD address (refer to the datasheet for your specific module)
LiquidCrystal_I2C lcd(0x27, 16, 4);
int counter = 0;

void setup() {
  // put your setup code here, to run once:
  lcd.init();  // Initialize the LCD
  lcd.backlight();  // Turn on the LCD backlight
  //lcd.blink_on();
  //lcd.setCursor(0, 0);  // Set the cursor to the first column of the first row
  //lcd.print("Electronics Simplified");  // Print a message
}

void loop() {
  // put your main code here, to run repeatedly:
  lcd.setCursor(0,0);
  lcd.print("Temp:");

  lcd.setCursor(0,1);
  lcd.print("Wind:");

  lcd.setCursor(0,2);
  lcd.print("Count:");
  lcd.print(counter);
  delay(5000);
  lcd.clear();
  counter++;

  showDisplay(counter % 2 == 0);
}

void showDisplay(bool b)
{
  if(b)
  {
    lcd.noBacklight();
    lcd.noDisplay();
  }
  else
  {
    lcd.backlight();
    lcd.display();
  }
}

