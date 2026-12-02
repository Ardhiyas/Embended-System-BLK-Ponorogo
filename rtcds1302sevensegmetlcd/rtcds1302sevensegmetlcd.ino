#include <LiquidCrystal_I2C.h>
#include <TM1637Display.h>
#include <ThreeWire.h>
#include <RtcDS1302.h>

int pinCLK = 4;
int pinDIO = 5;
TM1637Display display(pinCLK, pinDIO);

int pinDAT = 7;
int pinCLK_RTC = 6;
int pinRST = 8;
ThreeWire myJAMMMM(pinDAT, pinCLK_RTC, pinRST);

RtcDS1302<ThreeWire> Rtc(myJAMMMM);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {

  lcd.init();
  lcd.backlight();

  display.setBrightness(7);

  Rtc.Begin();
  RtcDateTime wakuPC(__DATE__, __TIME__);
  
  if (Rtc.IsDateTimeValid() == false) {
    Rtc.SetDateTime(wakuPC + 1 * 7 * 60 * 60);
  }

  if (Rtc.GetIsWriteProtected() == true) {
    Rtc.SetIsWriteProtected(false);
  }
  if (Rtc.GetIsRunning() == false) {
    Rtc.SetIsRunning(true);
  }
}

void loop() {
  RtcDateTime saiki = Rtc.GetDateTime();
  int tahun   = saiki.Year();
  int bulan   = saiki.Month();
  int tanggal = saiki.Day();
  int jam     = saiki.Hour();
  int menit   = saiki.Minute();
  int detik   = saiki.Second();

  int waktuTM1637 = (jam * 100) + menit;
  if (detik % 2 == 0) {

    display.showNumberDecEx(waktuTM1637, 0b01000000, true);
  } else {
    display.showNumberDecEx(waktuTM1637, 0, true);
  }

  lcd.setCursor(0, 0);
  lcd.print("TGL: ");
  
  if (tanggal < 10) {
    lcd.print("0"); 
  }
  lcd.print(tanggal);
  lcd.print("/");

  if (bulan < 10) {
    lcd.print("0");
  }
  lcd.print(bulan);
  lcd.print("/");
  lcd.print(tahun);

  lcd.setCursor(0, 1);
  lcd.print("JAM: ");

  if (jam < 10) {
    lcd.print("0");
  }
  lcd.print(jam);
  lcd.print(":");

  if (menit < 10) {
    lcd.print("0");
  }
  lcd.print(menit);
  lcd.print(":");

  if (detik < 10) {
    lcd.print("0");
  }
  lcd.print(detik);

  delay(500);
}