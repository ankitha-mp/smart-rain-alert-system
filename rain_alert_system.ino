#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define REMOTEXY_MODE__ESP8266_HARDSERIAL_CLOUD


// RemoteXY connection settings 
#define REMOTEXY_SERIAL Serial
#define REMOTEXY_SERIAL_SPEED 19200
#define REMOTEXY_WIFI_SSID "honor"
#define REMOTEXY_WIFI_PASSWORD "9538981779"
#define REMOTEXY_CLOUD_SERVER "cloud.remotexy.com"
#define REMOTEXY_CLOUD_PORT 6376
#define REMOTEXY_CLOUD_TOKEN "e30bd7a1f489ccea37c9cf8f8d9ee6ce"


#include <RemoteXY.h>

// RemoteXY GUI configuration  
// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =   // 107 bytes V19 
  { 255,0,0,15,0,100,0,19,0,0,0,0,31,1,106,200,1,1,7,0,
  67,62,17,40,10,78,2,26,2,67,62,44,40,10,78,2,26,2,65,76,
  92,18,18,112,67,61,66,40,10,78,2,26,2,129,3,18,51,9,64,17,
  84,101,109,112,101,114,97,116,117,114,101,0,129,11,45,40,10,64,17,72,
  117,109,105,100,105,116,121,0,129,3,66,54,10,64,17,82,97,105,110,32,
  83,101,110,115,111,114,0 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // output variables
  float value_01;
  float value_02;
  uint8_t led_01_r; // =0..255 LED Red brightness, from 0 to 255
  uint8_t led_01_g; // =0..255 LED Green brightness, from 0 to 255
  uint8_t led_01_b; // =0..255 LED Green brightness, from 0 to 255
  float value_03;

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)
 
 
/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////




#define DHTTYPE DHT11
#define DHTPIN A1
DHT dht(DHTPIN,DHTTYPE);

LiquidCrystal_I2C lcd(0x27,16,2);  

void setup() {
  // put your setup code here, to run once:
dht.begin();
lcd.init();

  RemoteXY_Init ();  // initialization by macros 
  
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Smart Rain");
  lcd.setCursor(0,1);
  lcd.print("Monitoring System");
  delay(1500);
}
String a;
void loop() {
RemoteXY_Handler ();
   
  // put your main code here, to run repeatedly:
  int sensorValue = analogRead(A0);
  float t=dht.readTemperature();
  float h=dht.readHumidity();
RemoteXY.value_01=t;
RemoteXY.value_02=h;
RemoteXY.value_03=sensorValue;
  if (sensorValue < 300) {
    a="Now";
    RemoteXY.led_01_b=0;
RemoteXY.led_01_g=255;
RemoteXY.led_01_r=0;
  }
  else if (h > 85 && sensorValue < 700) {
   a="High Chance";
    RemoteXY.led_01_b=0;
RemoteXY.led_01_g=255;
RemoteXY.led_01_r=0;
  }
  else if (h > 70) {
   // Serial.println("Rain Status: MAYBE");
    a="Maybe";
    RemoteXY.led_01_b=255;
RemoteXY.led_01_g=0;
RemoteXY.led_01_r=0;
  }
  else {
    a="No";
    RemoteXY.led_01_b=0;
RemoteXY.led_01_g=0;
RemoteXY.led_01_r=255;
 //   Serial.println("Rain Status: NO");
  }

lcd.init();
  lcd.setCursor(0,0);
  lcd.print("T: " +String(t)+" H: "+String(h));
  lcd.setCursor(0,1);
  lcd.print("Rain :"+a);
  delay(1000);
}
