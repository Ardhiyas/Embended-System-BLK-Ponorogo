#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD 16x2 pada alamat I2C 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definisi Pin
int pinIR = 13;
int pinTombol = 8;
int pinBuzzer = 12;

// Variabel untuk menyimpan memori dan jumlah
int nilaiCounter = 0;
int statusIRAkhir = HIGH;     // Memori status IR sebelumnya
int statusTombolAkhir = HIGH; // Memori status tombol sebelumnya

void setup() {
  // Memulai layar LCD
  lcd.init();
  lcd.backlight();
  
  // Mengatur mode pin
  pinMode(pinIR, INPUT); 
  pinMode(pinTombol, INPUT_PULLUP); // Tombol menggunakan pull-up internal
  pinMode(pinBuzzer, OUTPUT);

  // Menampilkan tampilan awal saat Arduino baru menyala
  updateLayar();
}

void loop() {
  // Membaca status sensor dan tombol saat ini
  int statusIRSekarang = digitalRead(pinIR);
  int statusTombolSekarang = digitalRead(pinTombol);

  // ==========================================
  // 1. LOGIKA SENSOR IR (MENGHITUNG)
  // ==========================================
  // Mayoritas modul sensor IR bernilai LOW saat ada halangan (tangan)
  // Kita cek apakah status BARU SAJA berubah dari HIGH (kosong) ke LOW (ada tangan)
  if (statusIRAkhir == HIGH && statusIRSekarang == LOW) {
    nilaiCounter++;       // Tambah 1 angka
    bunyiBuzzer(100);     // Beep pendek (100 milidetik)
    updateLayar();        // Perbarui tulisan di LCD
  }
  // Simpan status IR saat ini untuk dicek pada putaran loop berikutnya
  statusIRAkhir = statusIRSekarang;

  // ==========================================
  // 2. LOGIKA TOMBOL (RESET)
  // ==========================================
  // Mengecek apakah tombol BARU SAJA ditekan (HIGH ke LOW)
  if (statusTombolAkhir == HIGH && statusTombolSekarang == LOW) {
    nilaiCounter = 0;     // Kembalikan angka ke 0
    bunyiBuzzer(600);     // Beep panjang (600 milidetik) sebagai tanda reset
    updateLayar();        // Perbarui tulisan di LCD
  }
  // Simpan status tombol saat ini
  statusTombolAkhir = statusTombolSekarang;

  // Jeda sangat singkat (debounce) agar pembacaan tidak ganda akibat getaran mekanis
  delay(30); 
}
pin
// ==========================================
// FUNGSI KHUSUS: MEMPERBARUI TAMPILAN LCD
// ==========================================
void updateLayar() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Jumlah Objek:");
  
  lcd.setCursor(0, 1);
  lcd.print(nilaiCounter); // Menampilkan angka saat ini
}

// ==========================================
// FUNGSI KHUSUS: MENYALAKAN BUZZER
// ==========================================
void bunyiBuzzer(int durasi) {
  digitalWrite(pinBuzzer, HIGH);
  delay(durasi);
  digitalWrite(pinBuzzer, LOW);
}