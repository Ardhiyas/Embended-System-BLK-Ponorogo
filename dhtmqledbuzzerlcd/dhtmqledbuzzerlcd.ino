#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Definisi Pin
#define DHTPIN 2
#define DHTTYPE DHT22

const int pinBuzzer = 3;
const int pinLedMerah = 4;
const int pinLedHijau = 5;
const int pinMQ2 = A0;

// Inisialisasi Sensor & LCD
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinLedHijau, OUTPUT);
  pinMode(pinMQ2, INPUT);

  dht.begin();
  
  // Tampilan Awal
  lcd.setCursor(0, 0);
  lcd.print(" Inisialisasi... ");
  delay(1500);
  lcd.clear();
}

void loop() {
  // 1. Baca Nilai Sensor Gas MQ-2
  int nilaiAnalogMQ2 = analogRead(pinMQ2);
  float persenGas = (nilaiAnalogMQ2 / 1023.0) * 100.0;

  // 2. Baca Sensor DHT22 Langsung
  float kelembapan = dht.readHumidity();
  float suhu = dht.readTemperature();

  // ==========================================================
  // PRIORITAS 1: BAHAYA GAS (> 50%)
  // ==========================================================
  if (persenGas > 50.0) {
    digitalWrite(pinLedHijau, LOW);
    digitalWrite(pinBuzzer, HIGH); // Buzzer terus menyala

    // Tampilkan data ke LCD
    lcd.setCursor(0, 0);
    lcd.print("Gas Terdeteksi! "); 
    lcd.setCursor(0, 1);
    lcd.print("Nilai: ");
    lcd.print(persenGas, 1);
    lcd.print("%     ");

    // LED Merah Berkedip Cepat (0.1 detik / 100ms)
    digitalWrite(pinLedMerah, HIGH);
    delay(100);
    digitalWrite(pinLedMerah, LOW);
    delay(100);
  }

  // ==========================================================
  // PRIORITAS 2: BAHAYA SUHU ATAU KELEMBAPAN (> 50)
  // ==========================================================
  else if (suhu > 50.0 || kelembapan > 50.0) {
    digitalWrite(pinLedHijau, LOW);

    // Tampilkan data ke LCD
    lcd.setCursor(0, 0);
    lcd.print("Suhu/Kelem Terdeteksi");
    lcd.setCursor(0, 1);
    lcd.print("S:");
    lcd.print(suhu, 1);
    lcd.print("C L:");
    lcd.print(kelembapan, 1);
    lcd.print("%  ");

    // Buzzer & LED Merah Berkedip Bersamaan (0.5 detik / 500ms)
    digitalWrite(pinLedMerah, HIGH);
    digitalWrite(pinBuzzer, HIGH);
    delay(500);
    
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);
    delay(500);
  }

  // ==========================================================
  // KONDISI AMAN (SEMUA NORMAL)
  // ==========================================================
  else {
    digitalWrite(pinLedHijau, HIGH); // LED Hijau Menyala
    digitalWrite(pinLedMerah, LOW);  // LED Merah Mati
    digitalWrite(pinBuzzer, LOW);    // Buzzer Mati

    lcd.setCursor(0, 0);
    lcd.print(" Status: AMAN   ");
    lcd.setCursor(0, 1);
    lcd.print("G:");
    lcd.print((int)persenGas);
    lcd.print("% S:");
    lcd.print((int)suhu);
    lcd.print("C L:");
    lcd.print((int)kelembapan);
    lcd.print("% ");

    // Jeda pembacaan saat kondisi normal
    delay(1000);
  }
}