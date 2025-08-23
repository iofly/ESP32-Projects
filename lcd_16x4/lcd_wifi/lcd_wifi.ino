///4 female to female connectors from ESP32 to LCD I2C driver to drive the 16x4 display
//1: ESP32 pin D22 to I2C Serial Clock (SCL)
//2: ESP32 pin D21 to I2C Serial Data (SDA)
//3: ESP32 VIN to I2C VCC
//4: ESP32 GND to I2C GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>

const char* ssid = "WIFI_SSID";
const char* password = "WIFI_PASSWORD";

// Set the LCD address (refer to the datasheet for your specific module)
LiquidCrystal_I2C lcd(0x27, 16, 4);
int counter = 0;

void setup() {
  // put your setup code here, to run once:
  lcd.init();  // Initialize the LCD
  lcd.backlight();  // Turn on the LCD backlight


    Serial.begin(115200);
    delay(1000);
    int status = WL_IDLE_STATUS;
    Serial.println("\nConnecting");
    Serial.println(get_wifi_status(status));
    WiFi.begin(ssid, password);
    while(status != WL_CONNECTED){
        delay(500);
        status = WiFi.status();
        Serial.println(get_wifi_status(status));
    }

    Serial.println("\nConnected to the WiFi network");
    Serial.print("Local ESP32 IP: ");
    Serial.println(WiFi.localIP());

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
  delay(60000);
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

void display_network_info(){
    if(WiFi.status() == WL_CONNECTED) {
        Serial.print("[*] Network information for ");
        Serial.println(ssid);

        Serial.println("[+] BSSID : " + WiFi.BSSIDstr());
        Serial.print("[+] Gateway IP : ");
        Serial.println(WiFi.gatewayIP());
        Serial.print("[+] Subnet Mask : ");
        Serial.println(WiFi.subnetMask());
        Serial.println((String)"[+] RSSI : " + WiFi.RSSI() + " dB");
        Serial.print("[+] ESP32 IP : ");
        Serial.println(WiFi.localIP());
    }
}


String get_wifi_status(int status){
    switch(status){
        case WL_IDLE_STATUS:
        return "WL_IDLE_STATUS";
        case WL_SCAN_COMPLETED:
        return "WL_SCAN_COMPLETED";
        case WL_NO_SSID_AVAIL:
        return "WL_NO_SSID_AVAIL";
        case WL_CONNECT_FAILED:
        return "WL_CONNECT_FAILED";
        case WL_CONNECTION_LOST:
        return "WL_CONNECTION_LOST";
        case WL_CONNECTED:
        return "WL_CONNECTED";
        case WL_DISCONNECTED:
        return "WL_DISCONNECTED";
    }
}














