#include<Adafruit_BMP085.h>
#include<Adafruit_MPU6050.h>
#include<RTClib.h>
#include<Adafruit_GFX.h>
#include<Adafruit_SSD1306.h>
#include<Wire.h>

Adafruit_BMP085 bmp;
Adafruit_MPU6050 mpu;
Adafruit_SSD1306  oled(128,64,&Wire,-1);
RTC_DS1307 rtc;
TwoWire rtcWire = TwoWire(1);

#define scl 22
#define sda 21
#define rtcscl 26
#define rtcsda 25
#define red 2
#define green 4


void setup(){
  Serial.begin(9600);

  Wire.begin(sda,scl);
  rtcWire.begin(rtcsda,rtcscl);
  
  if(!bmp.begin(0x77)){
    Serial.println("bmp is not initialised");
  }
  else{
    Serial.println("bmp is initialised");
  }

  if(!mpu.begin(0x68)){
    Serial.println("mpu is not initialised");
  }
  else{
    Serial.println("mpu is initialised");
  }

  if(!rtc.begin(&rtcWire)){
    Serial.println("rtc is not initialised");
  }
  else{
    Serial.println("rtc is initialised");
  }

  pinMode(red,OUTPUT);
  pinMode(green,OUTPUT);

  if(!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println("oled is not initialised");
  }
  else{
    Serial.println("oled is initilaised");
  }

}

void loop() {

  float temp=bmp.readTemperature();
  float press=bmp.readPressure();
  float altitude=bmp.readAltitude();

  sensors_event_t a, g, tempEvent;
  mpu.getEvent(&a, &g, &tempEvent);

  DateTime now = rtc.now();

  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.println("SMART CLIMB MONITOR");


  oled.setCursor(0, 10);
  oled.print("TEMP: ");
  oled.print(temp);
  oled.println(" C");
  oled.setCursor(0, 20);
  oled.print("PRESS: ");
  oled.print(press / 100.0);
  oled.println(" hPa");
  

  oled.setCursor(0, 30);
  oled.print("ALT: ");
  oled.print(altitude, 1);
  oled.println(" m");
  oled.setCursor(0, 40);
  oled.print("A:");
  oled.print(a.acceleration.x, 1);
  oled.print(",");
  oled.print(a.acceleration.y, 1);
  oled.print(",");
  oled.print(a.acceleration.z, 1);
  oled.setCursor(0, 48);
  oled.print("G:");
  oled.print(g.gyro.x, 1);
  oled.print(",");
  oled.print(g.gyro.y, 1);
  oled.print(",");
  oled.print(g.gyro.z, 1);
  
 
  oled.setCursor(0, 56);
  oled.print(now.hour());
  oled.print(":");
  oled.print(now.minute());
  oled.print(":");
  oled.print(now.second());
  oled.display();

  if(press<95000 || altitude>1000){
    digitalWrite(red,HIGH);
    digitalWrite(green,LOW);
  }
  else{
    digitalWrite(red,LOW);
    digitalWrite(green,HIGH);
  }
}