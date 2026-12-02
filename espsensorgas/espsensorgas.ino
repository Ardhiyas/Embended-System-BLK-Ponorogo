#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- KREDENSIAL WI-FI ---
const char* ssid     = "POCO M7";
const char* password = "!!!!!!!!";

// --- DEFINISI PIN ESP32 ---
#define DHTPIN 4
#define DHTTYPE DHT22

const int pinBuzzer   = 18;
const int pinLedMerah = 19;
const int pinLedHijau = 5;
const int pinMQ2      = 34; // Pin Analog Input-only ESP32 (ADC1)

// --- INISIALISASI OBJECT ---
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
WebServer server(80);

// --- VARIABEL GLOBAL DATA SENSOR ---
float persenGas = 0.0;
float suhu = 0.0;
float kelembapan = 0.0;
String statusSistem = "AMAN";

// --- FUNGSI HALAMAN WEB (HTML + CSS) ---
void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='2'>"; // Refresh otomatis tiap 2 detik
  html += "<title>ESP32 Monitoring System</title>";
  html += "<style>";
  html += "body { font-family: Arial, sans-serif; text-align: center; background-color: #f4f4f9; margin: 0; padding: 20px; }";
  html += "h1 { color: #333; }";
  html += ".card-container { display: flex; justify-content: center; flex-wrap: wrap; gap: 15px; margin-top: 20px; }";
  html += ".card { background: white; padding: 20px; border-radius: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); width: 180px; }";
  html += ".card h3 { margin: 0; color: #666; font-size: 16px; }";
  html += ".card p { font-size: 28px; font-weight: bold; margin: 10px 0 0 0; color: #0275d8; }";
  
  // Warna status berdasarkan kondisi
  String statusColor = "#5cb85c"; // Hijau (Aman)
  if (statusSistem != "AMAN") statusColor = "#d9534f"; // Merah (Bahaya)
  
  html += ".status-card { background: " + statusColor + "; color: white; padding: 15px; border-radius: 10px; margin-top: 20px; font-size: 20px; font-weight: bold; }";
  html += "</style></head><body>";
  
  html += "<h1>Dashboard Monitoring ESP32</h1>";
  
  html += "<div class='status-card'>STATUS: " + statusSistem + "</div>";
  
  html += "<div class='card-container'>";
  html += "<div class='card'><h3>Kadar Gas</h3><p>" + String(persenGas, 1) + "%</p></div>";
  html += "<div class='card'><h3>Suhu</h3><p>" + String(suhu, 1) + " &deg;C</p></div>";
  html += "<div class='card'><h3>Kelembapan</h3><p>" + String(kelembapan, 1) + "%</p></div>";
  html += "</div>";
  
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  // Set resolusi ADC ESP32 ke 12-bit (0 - 4095)
  analogReadResolution(12);

  // Set I2C Pin (SDA: 23, SCL: 22)
  Wire.begin(23, 22);

  lcd.init();
  lcd.backlight();
  
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinLedHijau, OUTPUT);
  pinMode(pinMQ2, INPUT);

  dht.begin();
  
  // Tampilan LCD Membuka Koneksi WiFi
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi ");
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Tampilkan IP Address di LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected!");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
  delay(3000);
  lcd.clear();

  // Setup Web Server Routes
  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP Server Started");
}

void loop() {
  // Jalankan penanganan request Web Server
  server.handleClient();

  // 1. Baca Nilai Sensor Gas MQ-2
  int nilaiAnalogMQ2 = analogRead(pinMQ2);
  persenGas = (nilaiAnalogMQ2 / 4095.0) * 100.0;

  // 2. Baca Sensor DHT22
  kelembapan = dht.readHumidity();
  suhu = dht.readTemperature();

  if (isnan(kelembapan) || isnan(suhu)) {
    kelembapan = 0.0;
    suhu = 0.0;
  }

  // ==========================================================
  // PRIORITAS 1: BAHAYA GAS (> 50%)
  // ==========================================================
  if (persenGas > 50.0) {
    statusSistem = "BAHAYA GAS!";
    digitalWrite(pinLedHijau, LOW);
    digitalWrite(pinBuzzer, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Gas Terdeteksi! "); 
    lcd.setCursor(0, 1);
    lcd.print("Nilai: ");
    lcd.print(persenGas, 1);
    lcd.print("%     ");

    digitalWrite(pinLedMerah, HIGH);
    delay(100);
    digitalWrite(pinLedMerah, LOW);
    delay(100);
  }

  // ==========================================================
  // PRIORITAS 2: BAHAYA SUHU ATAU KELEMBAPAN (> 50)
  // ==========================================================
  else if (suhu > 50.0 || kelembapan > 50.0) {
    statusSistem = "SUHU/KELEM TINGGI!";
    digitalWrite(pinLedHijau, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Suhu/Kelem Tinggi");
    lcd.setCursor(0, 1);
    lcd.print("S:");
    lcd.print(suhu, 1);
    lcd.print("C L:");
    lcd.print(kelembapan, 1);
    lcd.print("%  ");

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
    statusSistem = "AMAN";
    digitalWrite(pinLedHijau, HIGH);
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);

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
  }
}