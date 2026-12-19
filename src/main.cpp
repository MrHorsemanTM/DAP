#include <Arduino.h>
#include <Servo.h>

// Yatay (horizontal) ve dikey (vertical) servo ayarları
Servo horizontal;
int servoh = 180;
const int servohLimitHigh = 180;
const int servohLimitLow  = 65;

Servo vertical;
int servov = 45;
const int servovLimitHigh = 80;
const int servovLimitLow  = 15;

// LDR analog pinleri (A0, A1, A2, A3)
const int ldrlt = A0; // LDR sol üst
const int ldrrt = A1; // LDR sağ üst
const int ldrld = A2; // LDR sol alt
const int ldrrd = A3; // LDR sağ alt

// Servo pinleri (9 ve 10)
const int PIN_SERVO_HORIZ = 9;
const int PIN_SERVO_VERT  = 10;

void setup() {
  Serial.begin(9600);

  horizontal.attach(PIN_SERVO_HORIZ);
  vertical.attach(PIN_SERVO_VERT);

  horizontal.write(servoh);
  vertical.write(servov);

  delay(3000);
}

void loop() {
  int lt = analogRead(ldrlt); // sol üst
  int rt = analogRead(ldrrt); // sağ üst
  int ld = analogRead(ldrld); // sol alt
  int rd = analogRead(ldrrd); // sağ alt

  int dtime = 10;
  int tol   = 50;

  int avt = (lt + rt) / 2; // üst ortalama
  int avd = (ld + rd) / 2; // alt ortalama
  int avl = (lt + ld) / 2; // sol ortalama
  int avr = (rt + rd) / 2; // sağ ortalama

  int dvert  = avt - avd; // dikey fark
  int dhoriz = avl - avr; // yatay fark

  Serial.print(avt);
  Serial.print(" ");
  Serial.print(avd);
  Serial.print(" ");
  Serial.print(avl);
  Serial.print(" ");
  Serial.print(avr);
  Serial.print(" ");
  Serial.print(dtime);
  Serial.print(" ");
  Serial.print(tol);
  Serial.println(" ");

  // Dikey eksen kontrolü
  if (-tol > dvert || dvert > tol) {
    if (avt > avd) {
      servov++;
      if (servov > servovLimitHigh) {
        servov = servovLimitHigh;
      }
    } else if (avt < avd) {
      servov--;
      if (servov < servovLimitLow) {
        servov = servovLimitLow;
      }
    }
    vertical.write(servov);
  }

  // Yatay eksen kontrolü
  if (-tol > dhoriz || dhoriz > tol) {
    if (avl > avr) {
      servoh--;
      if (servoh < servohLimitLow) {
        servoh = servohLimitLow;
      }
    } else if (avl < avr) {
      servoh++;
      if (servoh > servohLimitHigh) {
        servoh = servohLimitHigh;
      }
    } else if (avl == avr) {
      // Eşit durumda hareket yok
    }
    horizontal.write(servoh);
  }

  delay(dtime);
}