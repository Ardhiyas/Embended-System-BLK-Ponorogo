#include <virtuabotixRTC.h>
virtuabotixRTC myRTC(6,7,8);//CLK, DAT, RST

void setup(){
  Serial.begin(9600);
  //myRTC.setDS1302Time(15, 06, 23, 6, 10, 05, 2021);
  }
  void loop()
  {
    myRTC.updateTime();
    Serial.print(myRTC.dayofmonth);
    Serial.print("/");
    Serial.print(myRTC.month);
    Serial.print("/");
    Serial.println(myRTC.year);
    Serial.print(myRTC.hours);
    Serial.print(":");
    Serial.print(myRTC.minutes);
    Serial.print(":");
    Serial.println(myRTC.seconds);
    Serial.println("===================");
    delay(1000);
}
