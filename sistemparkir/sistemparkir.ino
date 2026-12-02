#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Inisialisasi Objek Servo & LCD
Servo palangServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definisi Pin Komponen
const int pinButton   = 2;
const int pinLedMerah = 4;
const int pinLedBiru  = 5;
const int pinTrig     = 6;
const int pinEcho     = 7;
const int pinServo    = 9;

// Ambang batas deteksi mobil lewat (dalam cm)
const int batasJarakMobil = 10; 

void setup() {
  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Inisialisasi Servo
  palangServo.attach(pinServo);
  palangServo.write(0); // Posisi awal palang menutup (0 derajat)

  // Inisialisasi Pin Output & Input
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinLedBiru, OUTPUT);
  pinMode(pinTrig, OUTPUT);
  pinMode(pinEcho, INPUT);
  pinMode(pinButton, INPUT_PULLUP);

  // Status awal LED (Merah Menyala = Pintu Tertutup)
  digitalWrite(pinLedMerah, HIGH);
  digitalWrite(pinLedBiru, LOW);

  // Tampilan Awal LCD
  lcd.setCursor(0, 0);
  lcd.print(" SISTEM PARKIR ");
  lcd.setCursor(0, 1);
  lcd.print("   OTOMATIS    ");
  delay(1500);
  lcd.clear();
}

void loop() {
  // Standby Display
  lcd.setCursor(0, 0);
  lcd.print("  SISTEM PARKIR ");
  lcd.setCursor(0, 1);
  lcd.print("Pintu: TERTUTUP ");
  
  digitalWrite(pinLedMerah, HIGH);
  digitalWrite(pinLedBiru, LOW);

  // Jika tombol tekan dipencet (KBL/Mobil mau masuk)
  if (digitalRead(pinButton) == LOW) {
    // 1. Buka Palang & Ubah Status LED
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinLedBiru, HIGH);
    palangServo.write(90); // Palang membuka 90 derajat

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" PALANG TERBUKA ");
    lcd.setCursor(0, 1);
    lcd.print(" SILAKAN MASUK  ");
    delay(1000);

    // 2. Tunggu Mobil Melewati Sensor Ultrasonik
    bool mobilLewat = false;
    
    while (!mobilLewat) {
      int jarak = bacaJarak();
      
      // Jika mobil terdeteksi di depan sensor (jarak <= 10 cm)
      if (jarak > 0 && jarak <= batasJarakMobil) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(" MOBIL LEWAT... ");
        
        // Tunggu sampai mobil selesai lewat (jarak kembali > 10 cm)
        while (bacaJarak() <= batasJarakMobil) {
          delay(100);
        }
        
        delay(1000); // Jeda tambahan setelah mobil lewat sempurna
        mobilLewat = true;
      }
      delay(100);
    }

    // 3. Tutup kembali Palang
    palangServo.write(0);
    digitalWrite(pinLedBiru, LOW);
    digitalWrite(pinLedMerah, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  PALANG TUTUP  ");
    lcd.setCursor(0, 1);
    lcd.print(" TERIMA KASIH   ");
    delay(1500);
    lcd.clear();
  }
}

// Fungsi Bantu untuk Membaca Sensor Ultrasonik
int bacaJarak() {
  digitalWrite(pinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);

  long durasi = pulseIn(pinEcho, HIGH);
  int jarak = durasi * 0.034 / 2;
  return jarak;
}