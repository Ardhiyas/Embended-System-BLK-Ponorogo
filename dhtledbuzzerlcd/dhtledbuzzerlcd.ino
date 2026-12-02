#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Mendefinisikan pin komponen
#define DHTPIN 2      
#define DHTTYPE DHT22 
int pinBuzzer = 3;
int pinLedMerah = 4;

// Batas suhu untuk menyalakan alarm (misal: 30 derajat Celcius)
float batasSuhuPanas = 35.0;

// Inisialisasi objek DHT dan LCD
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  
  // Mengatur mode pin output untuk alarm
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  
  lcd.setCursor(0, 0);
  lcd.print("Memulai Sensor..");
  
  dht.begin();
  delay(2000); 
  lcd.clear();
}

void loop() {
  // Sensor DHT22 membutuhkan jeda sekitar 2 detik
  delay(2000);

  float kelembapan = dht.readHumidity();
  float suhu = dht.readTemperature();

  if (isnan(kelembapan) || isnan(suhu)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Gagal membaca");
    lcd.setCursor(0, 1);
    lcd.print("sensor DHT22!");
    return; 
  }

  // Menampilkan Suhu di baris pertama
  lcd.setCursor(0, 0);
  lcd.print("Suhu  : ");
  lcd.print(suhu, 1); 
  lcd.print(" C  ");  

  // Menampilkan Kelembapan di baris kedua
  lcd.setCursor(0, 1);
  lcd.print("Lembap: ");
  lcd.print(kelembapan, 1); 
  lcd.print(" %  ");

  // ==========================================
  // LOGIKA ALARM SUHU TINGGI
  // ==========================================
  if (suhu >= batasSuhuPanas) {
    // Jika suhu melebihi batas, nyalakan alarm
    digitalWrite(pinLedMerah, HIGH);
    
    // Buzzer berbunyi bip-bip cepat
    bunyiAlarm(); 
  } else {
    // Jika suhu aman, matikan alarm
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);
  }
}

// Fungsi khusus untuk membuat suara alarm "bip-bip"
void bunyiAlarm() {
  digitalWrite(pinBuzzer, HIGH);
  delay(100);
  digitalWrite(pinBuzzer, LOW);
  delay(100);
  digitalWrite(pinBuzzer, HIGH);
  delay(100);
  digitalWrite(pinBuzzer, LOW);
}