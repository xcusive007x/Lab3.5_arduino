#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// --- กำหนดค่า DHT11 ---
#define DHTPIN D4
#define DHTTYPE DHT11
#define SDA_PIN D2
#define SCL_PIN D1
DHT dht(DHTPIN, DHTTYPE);

// --- กำหนดค่า LCD ---
// Address ของ LCD ส่วนใหญ่คือ 0x27 หรือ 0x3F
// กำหนดขนาดจอ: 16 ตัวอักษร, 2 บรรทัด
LiquidCrystal_I2C lcd(0x3F, 16, 2); 

void setup() {
  Serial.begin(115200);
  
  // เริ่มต้น DHT
  dht.begin();
  Wire.begin(SDA_PIN, SCL_PIN);

  // เริ่มต้น LCD
  lcd.init();      // สั่ง initialize จอ
  lcd.backlight(); // สั่งเปิดไฟพื้นหลัง (Backlight)
  
  // แสดงข้อความต้อนรับ
  lcd.setCursor(0, 0); // ไปที่ตัวอักษรที่ 0 บรรทัดที่ 0
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();     // ล้างหน้าจอ
}

void loop() {
  delay(2000); // หน่วงเวลาอ่านค่า DHT

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // เช็ค Error
  if (isnan(h) || isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    return;
  }

  // --- แสดงผลบรรทัดที่ 1 (Temperature) ---
  lcd.setCursor(0, 0);      // บรรทัดบนสุด
  lcd.print("Temp: ");
  lcd.print(t, 1);          // แสดงทศนิยม 1 ตำแหน่ง
  
  // ** เฉลยความท้าทาย: สัญลักษณ์องศา (°) **
  // ในตาราง ASCII ของ LCD ส่วนใหญ่ รหัส 223 (หรือ 0xDF) คือวงกลมเล็กๆ
  lcd.print((char)223);     
  lcd.print("C");

  // --- แสดงผลบรรทัดที่ 2 (Humidity) ---
  lcd.setCursor(0, 1);      // ขึ้นบรรทัดใหม่
  lcd.print("Humi: ");
  lcd.print(h, 1);
  lcd.print(" %");
}