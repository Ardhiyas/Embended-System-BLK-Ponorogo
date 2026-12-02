#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

int pinLed[] = {2, 3, 4, 5, 6, 7, 8}; 
int btnPenyebrang = 9;
int ledMerah = 10;
int ledKuning = 11;
int ledHijau = 12;
int pinBuzzer = 13;

byte polaAngka[] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

void setup() {
  lcd.init();
  lcd.backlight();
  
  for (int i = 0; i < 7; i++) {
    pinMode(pinLed[i], OUTPUT);
  }

  pinMode(btnPenyebrang, INPUT_PULLUP);
  pinMode(ledMerah, OUTPUT);
  pinMode(ledKuning, OUTPUT);
  pinMode(ledHijau, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);

  kondisiAwal();
}

void loop() {
  if (digitalRead(btnPenyebrang) == LOW) {
    jalankanSistemPenyeberangan();
    kondisiAwal(); 
  }
}

// ==========================================
// FUNGSI 1: KONDISI AWAL (KENDARAAN JALAN)
// ==========================================
void kondisiAwal() {
  digitalWrite(ledHijau, HIGH);
  digitalWrite(ledKuning, LOW);
  digitalWrite(ledMerah, LOW);
  digitalWrite(pinBuzzer, LOW);
  
  tampilkanAngka(0); 

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("   HATI  HATI   ");
  lcd.setCursor(0, 1); lcd.print("ORANG MENYEBRANG");
}

// ==========================================
// FUNGSI 2: SISTEM PENYEBERANGAN AKTIF
// ==========================================
void jalankanSistemPenyeberangan() {
  
  // --- FASE 1: LAMPU KUNING BERKEDIP ---
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(" SISTEM PENYEBERANG ");
  lcd.setCursor(0, 1); lcd.print("====================");
  lcd.setCursor(0, 2); lcd.print("Status: PERSIAPAN");
  lcd.setCursor(0, 3); lcd.print("Kendaraan Hati-Hati!");
  
  digitalWrite(ledHijau, LOW);
  
  // Membuat lampu kuning berkedip 6 kali (total sekitar 3 detik)
  for (int j = 0; j < 6; j++) {
    digitalWrite(ledKuning, HIGH);
    delay(250); // Nyala seperempat detik
    digitalWrite(ledKuning, LOW);
    delay(250); // Mati seperempat detik
  }

  // --- FASE 2: LAMPU MERAH BERKEDIP & MENGHITUNG MUNDUR ---
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(" SISTEM PENYEBERANG ");
  lcd.setCursor(0, 1); lcd.print("====================");
  lcd.setCursor(0, 2); lcd.print("KENDARAAN BERHENTI!!");
  lcd.setCursor(0, 3); lcd.print("SILAKAN MENYEBERANG!");

  // Hitung mundur dari 9 sampai 0
  for (int i = 9; i >= 0; i--) {
    tampilkanAngka(i); 
    
    // Merah dan Buzzer NYALA bersamaan
    digitalWrite(ledMerah, HIGH);
    digitalWrite(pinBuzzer, HIGH);
    delay(500); 
    
    // Merah dan Buzzer MATI bersamaan
    digitalWrite(ledMerah, LOW);
    digitalWrite(pinBuzzer, LOW);
    delay(500); 
  }
}

// ==========================================
// FUNGSI 3: MENAMPILKAN ANGKA KE 7-SEGMENT
// ==========================================
void tampilkanAngka(int angka) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(pinLed[i], bitRead(polaAngka[angka], i));
  }
}