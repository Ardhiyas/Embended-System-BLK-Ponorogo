#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Definisi Pin ESP32
const int pinSoil   = 34; // Sensor Kelembapan Tanah (ADC1)
const int pinRelay1 = 18; // Relay 1: Pompa Submersible (Air)
const int pinRelay2 = 19; // Relay 2: Pompa Dosing (Nutrisi/Pupuk)

// Inisialisasi LCD 16x2 I2C (Alamat default I2C: 0x27)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ambang batas kelembapan (ADC ESP32 12-bit: 0 - 4095)
// Semakin kering tanah, nilai ADC semakin tinggi (misal > 2500)
const int thresholdKering = 2500; 

bool sedangMenyiram = false;

void setup() {
  // Inisialisasi Serial Monitor
  Serial.begin(115200);
  Serial.println("=========================================");
  Serial.println("   SISTEM SMART FARMING ESP32 READY      ");
  Serial.println("=========================================");

  // Inisialisasi I2C (SDA = GPIO 23, SCL = GPIO 22)
  Wire.begin(23, 22);

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Inisialisasi Pin Relay (Kondisi Awal: LOW / Mati)
  pinMode(pinRelay1, OUTPUT);
  pinMode(pinRelay2, OUTPUT);
  digitalWrite(pinRelay1, LOW); 
  digitalWrite(pinRelay2, LOW); 

  analogReadResolution(12);

  // Display Awal LCD
  lcd.setCursor(0, 0);
  lcd.print(" SMART FARMING ");
  lcd.setCursor(0, 1);
  lcd.print(" ESP32 CONTROL ");
  delay(2000);
  lcd.clear();
}

void loop() {
  int nilaiSoil = analogRead(pinSoil);

  // Tampilkan nilai sensor rutin di Serial Monitor
  Serial.print("[SENSOR] ADC Soil Moisture: ");
  Serial.print(nilaiSoil);

  // Cek apakah batas kelembapan terpenuhi (tanah kering)
  if (nilaiSoil >= thresholdKering && !sedangMenyiram) {
    sedangMenyiram = true;
    Serial.println(" -> Status: KERING! Memulai Siklus...");

    // -----------------------------------------------------------
    // TAHAP 1: Pompa Submersible Menyala (Detik 0 s/d Detik 5)
    // -----------------------------------------------------------
    digitalWrite(pinRelay1, HIGH); // Relay 1 Aktif (Pompa Air ON)
    digitalWrite(pinRelay2, LOW);  // Relay 2 Mati (Dosing OFF)
    Serial.println("\n>> [TAHAP 1] Pompa Submersible (Relay 1) ON | Pompa Dosing (Relay 2) OFF");

    for (int detik = 5; detik > 0; detik--) {
      // Tampilan LCD
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("P1: ON  P2: OFF");
      lcd.setCursor(0, 1);
      lcd.print("Siram Air: ");
      lcd.print(detik);
      lcd.print("s ");

      // Log Serial Monitor
      Serial.print("   -> Menyiram Air (P1 ON), sisa waktu: ");
      Serial.print(detik);
      Serial.println(" detik");

      delay(1000);
    }

    // -----------------------------------------------------------
    // TAHAP 2: Pompa Dosing Ikut Menyala (Detik 5 s/d Detik 60)
    // Durasi penyiraman bersama = 55 detik total
    // -----------------------------------------------------------
    digitalWrite(pinRelay2, HIGH); // Relay 2 Aktif (Pompa Dosing ON)
    Serial.println("\n>> [TAHAP 2] Pompa Dosing (Relay 2) Ikut ON (Keduanya Menyala)");

    for (int detik = 55; detik > 0; detik--) {
      // Tampilan LCD
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("P1: ON  P2: ON ");
      lcd.setCursor(0, 1);
      lcd.print("Air+Nutri: ");
      lcd.print(detik);
      lcd.print("s ");

      // Log Serial Monitor
      Serial.print("   -> Air + Nutrisi (P1 & P2 ON), sisa waktu: ");
      Serial.print(detik);
      Serial.println(" detik");

      delay(1000);
    }

    // -----------------------------------------------------------
    // TAHAP 3: Matikan Kedua Pompa (Setelah 1 Menit)
    // -----------------------------------------------------------
    digitalWrite(pinRelay1, LOW); // Relay 1 Mati
    digitalWrite(pinRelay2, LOW); // Relay 2 Mati
    Serial.println("\n>> [SELESAI] Durasi 1 Menit Terpenuhi. Kedua Pompa Dimatikan.\n");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" SIKLUS SELESAI ");
    lcd.setCursor(0, 1);
    lcd.print(" Pompa Dimatikan ");
    delay(3000);
    
    sedangMenyiram = false;
    lcd.clear();
  } 
  
  // -----------------------------------------------------------
  // KONDISI STANDBY / BACA SENSOR
  // -----------------------------------------------------------
  else if (!sedangMenyiram) {
    digitalWrite(pinRelay1, LOW);
    digitalWrite(pinRelay2, LOW);

    if (nilaiSoil < thresholdKering) {
      Serial.println(" -> Status: LEMBAP (Standby)");
    } else {
      Serial.println(" -> Status: KERING");
    }

    // Update LCD Standby
    lcd.setCursor(0, 0);
    lcd.print("Soil ADC: ");
    lcd.print(nilaiSoil);
    lcd.print("    ");

    lcd.setCursor(0, 1);
    if (nilaiSoil < thresholdKering) {
      lcd.print("Status: LEMBAP  ");
    } else {
      lcd.print("Status: KERING  ");
    }
    
    delay(1000);
  }
}