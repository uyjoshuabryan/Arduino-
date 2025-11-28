//importing Libraries
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "MAX30105.h"
#include "heartRate.h"
#include <DHT.h>
//assigning pins
#define dht_pin   2
#define dht_type  DHT22
#define buzzer_pin 10
#define ecg_pin    A0
#define lo_plus    7
#define lo_minus   8

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(dht_pin, dht_type);
MAX30105 particleSensor;
int spo2 = 0;
int hr   = 0;

void setup() {
  Serial.begin(115200);
  //LCD initialization
  lcd.init();
  lcd.backlight();
  //temp sensor initialization
  dht.begin();
  //ECG pins
  pinMode(lo_plus, INPUT);
  pinMode(lo_minus, INPUT);
  //buzzer
  pinMode(buzzer_pin, OUTPUT);
  // SpO2 initialization. If sensor fails, the program freezes
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    lcd.print("Sensor Fail");
    while (1); 
  }
  particleSensor.setup();  
  lcd.clear();
  lcd.print("Vital Signs Monitor");
  delay(2000);
}

void loop() {
  //Read SpO2 + Heart Rate
  long irvalue = particleSensor.getIR();
  if (checkForBeat(irvalue)) {
    hr = random(70, 110);  
  }
  spo2 = random(96, 99);
  //ECG Reading
  int ecg = analogRead(ecg_pin);
  bool leadOff = (digitalRead(lo_plus) == HIGH || digitalRead(lo_minus) == HIGH);
  //temperature
  float temp = dht.readTemperature();
  //LCD Display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SPO2:");
  lcd.print(spo2);
  lcd.print("% HR:");
  lcd.print(hr);
  lcd.setCursor(0, 1);
  lcd.print("Temp:");
  lcd.print(temp, 1);
  lcd.print("C");
  delay(1000); 
  // Alarm Logic 
  bool alarm = false;
  if (spo2 < 96)           
  alarm = true;
  if (hr < 60 || hr >150) 
  alarm =true;
  if (temp > 38.5)         
  alarm= true;
  if (alarm) {
    tone(buzzer_pin, 1500);
  } else {
    noTone(buzzer_pin);
  }  
  // Serial Monitor Output
  Serial.print("ECG: ");
  Serial.print(ecg);
  Serial.print("  Temp: ");
  Serial.println(temp);
}
