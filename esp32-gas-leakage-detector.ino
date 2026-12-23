// ESP32 Gas Leakage Detector - Harshad Jadhav
// MQ-2/MQ-6 analog output -> GPIO34. Buzzer GPIO25, relay/fan GPIO26.
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define GAS_PIN 34
#define BUZZER_PIN 25
#define RELAY_PIN 26
// Calibrate: note clean-air RAW value in Serial Monitor, set threshold above it.
const int GAS_THRESHOLD = 1800;   // change after calibration
const int GAS_CLEAR = 1500;       // hysteresis
Adafruit_SSD1306 display(128,64,&Wire,-1);
bool alarm=false;
void setup(){
  Serial.begin(115200);
  pinMode(BUZZER_PIN,OUTPUT); pinMode(RELAY_PIN,OUTPUT);
  digitalWrite(RELAY_PIN,LOW);
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);
  display.clearDisplay(); display.setTextColor(WHITE); display.setTextSize(1);
  display.setCursor(0,0); display.println("Gas Detector"); display.display();
}
void loop(){
  int raw=analogRead(GAS_PIN);
  if(!alarm && raw>GAS_THRESHOLD) alarm=true;
  if(alarm && raw<GAS_CLEAR) alarm=false;
  digitalWrite(RELAY_PIN, alarm?HIGH:LOW);       // exhaust fan ON
  digitalWrite(BUZZER_PIN, alarm?HIGH:LOW);
  Serial.printf("Gas RAW=%d alarm=%d\n",raw,alarm);
  display.clearDisplay(); display.setCursor(0,0);
  display.printf("Gas RAW: %d\n",raw);
  display.println(alarm?"!! GAS LEAK !!":"Air: Normal");
  display.display();
  delay(500);
}
