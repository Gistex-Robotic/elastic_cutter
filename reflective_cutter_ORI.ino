#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.hpp>
#define PWM 5
#define PINA 6
#define PINB 7

LiquidCrystal_I2C lcd(0x27, 16, 2);


const int IR_RECEIVE_PIN = 10;
const int relay = A1;
const int runButton = 8;
int dir;
long prevT, act = 0;
float eprev = 0;
float eintegral = 0;
float kp = 0.5;//0.93;
float kd = 0.08;//0.09;
float ki = 0;
long currT;
float deltaT;
long pos = 0;
const float setPoint = 271.2792509040105;//264.4972686314102;//253.9173788461538;//132.037037;//131;//140;
// const float setPoint = 658.4;
int a, b, c, d = 0;
int menu = 1;
int nilaiakhir_ir = 0;
volatile long counter, temp = 0;
volatile unsigned int temp2, counter2 = 0;
unsigned int jumlah, proses, aencoder, bencoder, xencoder, yencoder, cencoder;
float uk, ukuran;


void menu1() {
  lcd.setCursor(0, 0);
  lcd.print("Step = ");
  lcd.print(counter);
  lcd.setCursor(0, 1);
  lcd.print("<Back");
  lcd.print("      ");
  lcd.setCursor(11, 1);
  lcd.print("Next>");
}

void menu2() {
  ukuran = aencoder * 0.1;
  lcd.setCursor(0, 0);
  lcd.print("PILIH UKURAN =  ");
  lcd.setCursor(0, 1);
  lcd.print(ukuran);
  lcd.print(" cm");
  lcd.print("                ");
}

void menu3() {
  lcd.setCursor(0, 0);
  lcd.print("PILIH JUMLAH = ");
  lcd.setCursor(0, 1);
  lcd.print(aencoder);
  lcd.print(" pcs");
  lcd.print("               ");
  proses = jumlah;
}

void menu4() {
  lcd.setCursor(0, 0);
  lcd.print("UKURAN =");
  lcd.print(ukuran);
  lcd.print(" cm");
  lcd.setCursor(0, 1);
  lcd.print("JUMLAH =");
  lcd.print(jumlah);
  lcd.print(" pcs      ");
}

void menu5() {
  lcd.setCursor(0, 0);
  lcd.print("  KONFIRMAS ?  ");
  lcd.setCursor(0, 1);
  lcd.print("TEKAN OK =PROSES");
}

void (*Reset)(void) = 0;  //reset


void decodeIR()  // Indicate what key is pressed
{
  lcd.clear();
  nilaiakhir_ir = 0;
  //  Serial.println(IrReceiver.decodedIRData.decodedRawData); // Print "old" raw data
  switch (IrReceiver.decodedIRData.decodedRawData) {  // compare the value to the following cases
    case 001:
      // Serial.println("Tombol maju ditekan");
      analogWrite(PWM, 80);
      dir = 1;
      delay(100);
      dir = 2;
      analogWrite(PWM, 0);
      break;
    case 002:
      // Serial.println("Tombol mundur ditekan");
      analogWrite(PWM, 80);
      dir = -1;
      delay(100);
      dir = 2;
      analogWrite(PWM, 0);
    case 3125149440:  // if the value is equal to 0xFD00FF
      // Serial.println("Tombol 1 ditekan");
      if (aencoder == 0)
        aencoder = 1;
      else
        aencoder = (aencoder * 10) + 1;
      break;
    case 3108437760:
      // Serial.println("Tombol 2 ditekan");
      if (aencoder == 0)
        aencoder = 2;
      else
        aencoder = (aencoder * 10) + 2;
      break;
    case 3091726080:
      // Serial.println("Tombol 3 ditekan");
      if (aencoder == 0)
        aencoder = 3;
      else
        aencoder = (aencoder * 10) + 3;
      break;
    case 3141861120:
      // Serial.println("Tombol 4 ditekan");
      if (aencoder == 0)
        aencoder = 4;
      else
        aencoder = (aencoder * 10) + 4;
      break;
    case 3208707840:
      // Serial.println("Tombol 5 ditekan");
      if (aencoder == 0)
        aencoder = 5;
      else
        aencoder = (aencoder * 10) + 5;
      break;
    case 3158572800:
      // Serial.println("Tombol 6 ditekan");
      if (aencoder == 0)
        aencoder = 6;
      else
        aencoder = (aencoder * 10) + 6;
      break;
    case 4161273600:
      // Serial.println("Tombol 7 ditekan");
      if (aencoder == 0)
        aencoder = 7;
      else
        aencoder = (aencoder * 10) + 7;
      break;
    case 3927310080:
      // Serial.println("Tombol 8 ditekan");
      if (aencoder == 0)
        aencoder = 8;
      else
        aencoder = (aencoder * 10) + 8;
      break;
    case 4127850240:
      // Serial.println("Tombol 9 ditekan");
      if (aencoder == 0)
        aencoder = 9;
      else
        aencoder = (aencoder * 10) + 9;
      break;
    case 3860463360:
      // Serial.println("Tombol 0 ditekan");
      if (aencoder == 0)
        aencoder = 0;
      else
        aencoder = (aencoder * 10) + 0;
      break;
    case 3877175040:
      nilaiakhir_ir = 1;
      // Serial.println("Tombol up ditekan");
      analogWrite(PWM, 96);
      digitalWrite(PINA, LOW);
      digitalWrite(PINB, HIGH);
      delay(100);
      digitalWrite(PINA, HIGH);
      digitalWrite(PINB, LOW);
      analogWrite(PWM, 0);
      //      counter = 0;
      break;
    case 2907897600:
      nilaiakhir_ir = 2;
      // Serial.println("Tombol down ditekan");
      analogWrite(PWM, 96);
      digitalWrite(PINA, HIGH);
      digitalWrite(PINB, LOW);
      delay(100);
      digitalWrite(PINA, LOW);
      digitalWrite(PINB, LOW);
      analogWrite(PWM, 0);
      //      counter = 0;
      break;
    case 2774204160:
      // Serial.println("Tombol Next ditekan");
      menu++;
      delay(200);
      // Serial.print("Menu ke ="); //Serial.println(menu);
      break;
    case 4144561920:
      // Serial.println("Tombol Prev ditekan");
      lcd.clear();
      menu--;
      delay(200);
      // Serial.print("Menu ke ="); //Serial.println(menu);
      break;
    case 3810328320:  // ok
      // Serial.println("Tombol OK ditekan");
      if (menu == 1) {
        act = ukuran;
        menu = 3;
      } else if (menu == 2) {
        // Serial.println(ukuran);
        uk = ukuran;
        act = (uk * setPoint);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Step = ");
        lcd.print(act);
        lcd.setCursor(0, 1);
        lcd.print("SAVED");
        delay(1500);
        menu = 3;
        aencoder = 0;
      } else if (menu == 3) {
        // Serial.println("AAA");
        jumlah = aencoder;
        proses = jumlah;
        // Serial.println(jumlah);
        lcd.setCursor(11, 1);
        lcd.print("SAVED");
        delay(200);
        menu = 4;
        aencoder = 0;
      } else if (menu == 5) {
        counter = 0;
        for (jumlah; jumlah > 0; jumlah--) {
          lcd.clear();
          counter = 0;
          jalan();
          // Serial.println(jumlah);
        }
        if (jumlah == 0) {
          // Reset();
          menu = 1;
          ukuran = 0;
          proses = 0;
          aencoder = 0;
          counter = 0;
        }
      }
      break;
    case 4061003520:
      lcd.setCursor(0, 0);
      lcd.print(" PROGRAM  RESET ");
      //      beep(500);
      Reset();
      break;
    case 3910598400:  //*
      if (menu == 5 || menu == 1) {
        lcd.setCursor(0, 0);
        lcd.print(" PROSES CUTTING ");
        lcd.setCursor(0, 1);
        lcd.print("SILAHKAN  TUNGGU");
        RelayMainCut(500);
        //        counter = 0;
      }
      //      beep(500);
      //      return setup();
      break;

    case 0:
      // decode_repeat(nilaiakhir_ir);
      //    beep(200);
      break;

    default:
      break;
  }
  if (menu > 5 || menu < 1) {
    lcd.clear();
    menu = 1;
    delay(200);
  }
}

void RelayMainCut(int durasirelay) {
  delay(500);
  digitalWrite(relay, LOW);
  delay(durasirelay);
  digitalWrite(relay, HIGH);
  // delay(5000 );
  // delay(durasirelay / 2);
  lcd.init();
  lcd.clear();
  counter = 0;
  digitalWrite(relay, HIGH);
}

void tombolRun() {
  if (digitalRead(runButton) == LOW) {
    ukuran = 30.1;
    act = (ukuran)*setPoint;
    jumlah = 10;
    proses = 10;
    menu = 5;
    counter = 0;

    for (jumlah; jumlah > 0; jumlah--) {
      lcd.clear();
      counter = 0;
      jalan();
    }
    if (jumlah == 0) {
      menu = 1;
      ukuran = 0;
      proses = 0;
      aencoder = 0;
      counter = 0;
    }
  }
}

void setMotor(int dir, int pwmVal, int pwm, int in1, int in2) {
  analogWrite(PWM, pwmVal);
  if (dir == 1) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  } else if (dir == -1) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }
}

void setup() {
  Wire.begin();
  lcd.init();
  Serial.begin(115200);
  Serial.println("INIT");
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  attachInterrupt(0, ai0, RISING);
  attachInterrupt(1, ai1, RISING);
  pinMode(runButton, INPUT_PULLUP);
  lcd.backlight();
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  pinMode(PINB, OUTPUT);
  pinMode(relay, OUTPUT);
  digitalWrite(relay, HIGH);
  digitalWrite(PINA, LOW);
  digitalWrite(PINB, LOW);
  // put your setup code here, to run once:
}

void jalan() {
  lcd.setCursor(0, 0);
  lcd.print(" MESIN BERJALAN ");
  lcd.setCursor(0, 1);
  lcd.print(jumlah);
  lcd.print('/');
  lcd.print(proses);
  lcd.setCursor(8, 1);
  lcd.print(ukuran);
  lcd.print("cm");

  //kalkulasi
  long currT;
  float deltaT;
  int e;
  float pwr;
  c, d, counter, pos = 0;
  for (int osi = 20; osi >= 5;) {
    currT = micros();
    deltaT = ((float)(currT - prevT)) / (1.0e6);
    prevT = currT;
    pos = 0;
    noInterrupts();
    pos = counter;
    interrupts();
    long e = pos - act;
    float dedt = (e - eprev) / deltaT;
    eintegral = eintegral + e * deltaT;
    float u = kp * e + kd * dedt + ki * eintegral;
    pwr = fabs(u);
    if (pwr > 160) {
      pwr = 160;
    } else if (pwr <= 110 && pwr >= 2) {
      pwr = 110  ;
    }
    int dir = 1;
    if (u < 0) {
      dir = -1;
    }
    if ((act - pos) >= -3 && (act - pos) <= 3) {
      osi = osi - 50;
      dir = 2;
    } else {
      osi++;
    }
    setMotor(dir, pwr, PWM, PINA, PINB);
    eprev = e;
    Serial.print(act);
    Serial.print(" ");
    Serial.print(pos);
    Serial.print(" ");
    Serial.print(pwr);
    Serial.print(" ");
    Serial.print(osi);
    Serial.println();
  }
  int dir = 2;
  setMotor(dir, pwr, PWM, PINA, PINB);
  RelayMainCut(500);
  digitalWrite(relay, HIGH);
  pos = 0;
  counter = 0;
}

void loop() {
  if (IrReceiver.decode()) {
    decodeIR();
    IrReceiver.resume();
  }
  switch (menu) {
    case 1:
      menu1();
      c = 0;
      jumlah, ukuran, a = 0;
      break;
    case 2:
      menu2();
      break;
    case 3:
      menu3();
      break;
    case 4:
      menu4();
      break;
    case 5:
      menu5();
      break;
  }
  if (counter != temp) {
    temp = counter;
  }
  tombolRun();
  // put your main code here, to run repeatedly:
}

void ai0() {
  if (digitalRead(3) == HIGH) {
    counter--;
  } else {
    counter++;
  }            
}
void ai1() {
  if (digitalRead(2) == HIGH) {
    counter++;
  } else {
    counter--;
  }
}
