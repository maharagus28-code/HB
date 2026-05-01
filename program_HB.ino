#include <ESP8266WiFi.h>
#include "ThingSpeak.h"
#include <Wire.h>
#include "MAX30105.h"
#include <Wire.h>

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

String apiKey = "WYGV4CNS12V7YEBK";
const char *ssid =  "MEDIRAN1";     // replace with your wifi ssid and wpa2 key
const char *pass =  "MEDIRAN1karangsari";
const char* server = "api.thingspeak.com";

MAX30105 particleSensor;
int Red;
int Infra;
float A;
float B;
float C;
byte tombol = 2; 
int x;           
int nilaitombol;

WiFiClient client;

void setup() 
{
       Serial.begin(9600);
       delay(10);
       lcd.init();
       lcd.backlight();

       pinMode(tombol, INPUT);

       Serial.println("Connecting to ");
       Serial.println(ssid);
      lcd.setCursor(0,0);
      lcd.print("CONNECTING..");       
 
 
       WiFi.begin(ssid, pass);
 
      while (WiFi.status() != WL_CONNECTED) 
     {
            delay(500);
            Serial.print(".");
     }
      lcd.setCursor(0,0);
      lcd.print("WiFi connected");
      lcd.setCursor(0,1);
      lcd.print("UNBI HOTSPOT");
      Serial.println("");
      Serial.println("WiFi connected");
      delay(2000);
      lcd.clear();

    if (particleSensor.begin() == false) {
		Serial.println("MAX30102 was not found. Please check wiring/power.");
		while (1);
	    }
	  particleSensor.setup(); //Configure sensor. Use 6.4mA for LED drive

lcd.setCursor(0,0);
lcd.print("WIRELESS GLUCO &");
Serial.println("WIRELESS GLUCO");

lcd.setCursor(0,1);
lcd.print("HEMOGLOBIN METER");
Serial.println("HEMOGLOBIN METER");
delay(4000);
lcd.clear();


}

void loop (){

Red = particleSensor.getRed();
Serial.print("Red :");
Serial.println(Red);

Infra = particleSensor.getIR();
Serial.print("Infrared :");
Serial.println(Infra);

x= digitalRead(tombol);
if(x == LOW){
nilaitombol++;
Serial.print(nilaitombol);
delay(500);
}


  if (client.connect(server,80))  
    {  
      
          if(nilaitombol==0);{
          Serial.println("TEKAN TOMBOL");
          lcd.setCursor(2, 0);
          lcd.print("TEKAN TOMBOL");
          lcd.setCursor(1, 1);
          lcd.print("POSISIKAN JARI");

          }

          if (nilaitombol == 1 )
          {
            lcd.clear();
            lcd.setCursor(5, 0);
            lcd.print("MULAI");
            delay(1000);
            lcd.clear();

            lcd.setCursor(7, 0);
            lcd.print("1");
            lcd.setCursor(3, 1);
            lcd.print("TAHAN JARI");
            delay(1000);


            lcd.setCursor(7, 0);
            lcd.print("2");
            lcd.setCursor(3, 1);
            lcd.print("TAHAN JARI");            
            delay(1000);


            lcd.setCursor(7, 0);
            lcd.print("3");
            lcd.setCursor(3, 1);
            lcd.print("TAHAN JARI");
            delay(1000);
            lcd.clear();            



            A = Red+Infra;
            B = A/150245*100;
            C = A/141737*10;
              Serial.print("nilai gluko meter :");
              Serial.println(B);
              Serial.print("nilai Hemoglobin :");
              Serial.println(C);

            lcd.setCursor(0, 0);
            lcd.print("NILAI GL :");
            lcd.setCursor(10, 0);
            lcd.print(B);

            lcd.setCursor(0, 1);
            lcd.print("NILAI HB :"); 
            lcd.setCursor(10, 1);
            lcd.print(C);



                                            
            String postStr = apiKey;
            postStr +="&field1=";
            postStr += String(B);
            postStr +="&field2=";
            postStr += String(C);
            postStr += "\r\n\r\n";
        
              client.print("POST /update HTTP/1.1\n");
              client.print("Host: api.thingspeak.com\n");
              client.print("Connection: close\n");
              client.print("X-THINGSPEAKAPIKEY: "+apiKey+"\n");
              client.print("Content-Type: application/x-www-form-urlencoded\n");
              client.print("Content-Length: ");
              client.print(postStr.length());
              client.print("\n\n");
              client.print(postStr);
              delay(14000);
              nilaitombol++;
              Serial.print(nilaitombol);              
            Serial.println("%. Send to Thingspeak.");
          }

          if (nilaitombol == 2 )
          {
            lcd.clear();
            lcd.setCursor(1, 0);
            lcd.print("DATA TERKIRIM"); 

            //lcd.setCursor(2, 1);
            //lcd.print("TEKAN TOMBOL"); 

            delay(2000);
            nilaitombol=3;
            
          }   

          if (nilaitombol == 3 )
          {
            lcd.clear();
            lcd.setCursor(5, 0);
            lcd.print("RESET"); 
            delay(2000);
            lcd.clear();
            nilaitombol=0;
            
          }           
      
    }
client.stop();
//Serial.println("Waiting...");

}


