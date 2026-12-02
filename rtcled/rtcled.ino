#include <TM1637Display.h>

// --- Konfigurasi Pin TM1637 ---
#define CLK_PIN 2
#define DIO_PIN 3
TM1637Display display(CLK_PIN, DIO_PIN);

// --- ATUR WAKTU AWAL DI SINI ---
int jam = 9;     // Contoh: Jam 14 (2 siang)
int menit = 23;   // Contoh: Menit ke-30
int detik = 0;    // Detik mulai dari 0

// Variabel untuk perhitungan waktu 1 detik
unsigned long previousMillis = 0;
const long interval = 1000; // 1000 ms = 1 detik

// Variabel untuk kedip titik dua (colon)
bool showColon = false;
unsigned long colonMillis = 0;

void setup() {
  // Atur tingkat kecerahan display (0 sampai 7)
  display.setBrightness(5);
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. Logika perhitungan waktu (detik, menit, jam)
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    detik++;
    if (detik >= 60) {
      detik = 0;
      menit++;
      if (menit >= 60) {
        menit = 0;
        jam++;
        if (jam >= 24) {
          jam = 0; // Reset ke jam 00:00 jika sudah 24 jam
        }
      }
    }
  }

  // 2. Logika kedip titik dua (colon) tiap 0.5 detik
  if (currentMillis - colonMillis >= 500) {
    colonMillis = currentMillis;
    showColon = !showColon;
  }

  // 3. Gabungkan Jam dan Menit menjadi format 4 digit (Contoh: Jam 14, Menit 30 -> 1430)
  int displayTime = (jam * 100) + menit;

  // 4. Kirim data angka ke modul TM1637
  if (showColon) {
    display.showNumberDecEx(displayTime, 0b01000000, true); // Titik dua NYALA
  } else {
    display.showNumberDecEx(displayTime, 0, true);          // Titik dua MATI
  }
}