#include <Arduino.h>
#include "LOLIN_HP303B.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HTTPClient.h>
#include <WiFi.h>

const char* ssid = "Robotics Institute of Kenya";
const char* password = "RObOT1C&#357";

// Your Flask server address (change this to match YOUR PC )
String serverURL = "http://192.168.1.56:5000/api/hp303b";

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define SCREEN_RESET -1 // Reset pin is -1 to mean you are not connecting it to any pin
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display( SCREEN_WIDTH, SCREEN_HEIGHT,&Wire,SCREEN_RESET);

LOLIN_HP303B hp303b;

void setup()
{
    Serial.begin(115200);
    //Wifi connect
    WiFi.begin(ssid,password);
    Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
   //hp303 Brometric sensor connect
    hp303b.begin(); // I2C address = 0x77 ; HP303B.begin(0x76); //I2C address = 0x76
   //display connect
    display.begin(SSD1306_SWITCHCAPVCC,SCREEN_ADDRESS);   // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
    display.clearDisplay();
    display.display();
    delay(2000);
}

void loop()
{
    int32_t temperature;
    int32_t pressure;
    int16_t oversampling = 7;

    if (hp303b.measureTempOnce(temperature, oversampling) == 0)
    {
    Serial.printf("Temperature: %d \n",temperature);
    }
    else
    {
        Serial.println("Temperature read error");
    }

// Pressure measurement behaves like temperature measurement
if(hp303b.measurePressureOnce(pressure, oversampling) == 0)
{
Serial.printf("Temperature: %d \n", pressure);  
}
else
{
    Serial.println("Pressure read error");
}

// Wait some time
delay(3000);

display.clearDisplay();
display.setTextColor(SSD1306_WHITE);
display.setTextSize(1);
display.setCursor(0,0);
display.print("HP303B");
display.setCursor(0,20);
display.printf("Temp: %d \n", temperature);
display.setCursor(0,40);
display.printf("Press: %d \n", pressure);
display.display();

//send data to Mongodb
if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;
    http.begin(serverURL);

    http.addHeader("Content-Type", "application/json");

    // JSON you send to Flask
    String jsonData = "{\"temperature\":" + String(temperature) +
                      ",\"pressure\":" + String(pressure) +"}";

    int httpResponseCode = http.POST(jsonData);

    Serial.print("Server Response: ");
    Serial.println(httpResponseCode);

    if(httpResponseCode > 0){
      String response = http.getString();
      Serial.println(response);
    } else {
      Serial.println("Error sending POST request");
    }

    http.end();
  }
  delay(5000);

}