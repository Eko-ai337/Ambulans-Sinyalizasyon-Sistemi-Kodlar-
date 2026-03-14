#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <SPI.h>
#include <MFRC522.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SS_PIN 10
#define RST_PIN 9
MFRC522 rfid(SS_PIN, RST_PIN);

// KULLANICI BİLGİLERİ
byte ekremUID[] = {0x23, 0x46, 0x28, 0xFD};
const String ekremSifre = "0730#";

byte haticeUID[] = {0xB3, 0xE2, 0x73, 0xF5};
const String haticeSifre = "1230#";

// UID Karşılaştırma Fonksiyonu
bool checkUID(byte *id1, byte *id2) {
  for (byte i = 0; i < 4; i++) {
    if (id1[i] != id2[i]) return false;
  }
  return true;
}

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {8, 7, 6, 5}; 
byte colPins[COLS] = {4, 3, A2, A1}; 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int potPin = A0;
String inputPassword = "";
int step = 0; 
int aktifKullanici = 0; 

void setup() {
  lcd.begin(); 
  lcd.backlight();
  SPI.begin();
  rfid.PCD_Init();
  Serial.begin(9600);
  
  lcd.setCursor(0, 0);
  lcd.print("Potu cevir");
  Serial.println("Potu cevir");
}

void loop() {
  // ADIM 0: Potansiyometre
  if (step == 0) {
    if (analogRead(potPin) > 1000) {
      lcd.clear();
      lcd.print("DUR! Onaylandi");
      Serial.println("DUR! Onaylandi");
      delay(1500);
      lcd.clear();
      lcd.print("Kart okuttun");
      Serial.println("Kart okuttun");
      step = 1;
    }
  }

  // ADIM 1: RFID Kontrol
  else if (step == 1) {
    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
      if (checkUID(rfid.uid.uidByte, ekremUID)) {
        aktifKullanici = 1;
        lcd.clear();
        lcd.print("Sln: Ekrem C.");
        Serial.println("Sln: Ekrem C.");
        step = 2;
      } 
      else if (checkUID(rfid.uid.uidByte, haticeUID)) {
        aktifKullanici = 2;
        lcd.clear();
        lcd.print("Sln: Hatice C.");
        Serial.println("Sln: Hatice C.");
        step = 2;
      } 
      else {
        lcd.clear();
        lcd.print("Gecersiz Kart!");
        Serial.println("Gecersiz Kart!");
        delay(1500);
        lcd.clear();
        lcd.print("Kart okuttun");
        Serial.println("Kart okuttun");
      }
      
      if(step == 2) {
        delay(1000);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Sifre Giriniz:"); // Başlık üst satıra
         Serial.println("Sifre Giriniz:"); // Başlık üst satıra
      }
      rfid.PICC_HaltA();
    }
  }

  // ADIM 2: Şifre Girişi
  else if (step == 2) {
    char key = keypad.getKey();
    if (key) {
      inputPassword += key;
      // Yıldızları her zaman alt satıra (1. satır) yazıyoruz:
      lcd.setCursor(inputPassword.length() - 1, 1);
      lcd.print("*");
      Serial.println("*");

      if (key == '#') {
        bool sifreDogru = false;
        if (aktifKullanici == 1 && inputPassword == ekremSifre) sifreDogru = true;
        if (aktifKullanici == 2 && inputPassword == haticeSifre) sifreDogru = true;

        if (sifreDogru) {
          lcd.clear();
          lcd.print("Kilit acildi");
          Serial.println("Kilit acildi");
          lcd.setCursor(0, 1);
          if (aktifKullanici == 1) lcd.print("Hsg: Ekrem C.");
          else {
          lcd.print("Hsg: Hatice C.");
            Serial.println("Hsg: Hatice C.");
          }
          step = 3; 
        } else {
          lcd.clear();
          lcd.print("Hatali Sifre!");
          Serial.println("Hatali Sifre!");
          delay(2000);
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Sifre Giriniz:");
          Serial.println("Sifre Giriniz:");
          inputPassword = "";
        }
      }
    }
  }
} // Ana loop bitiş parantezi (Eksik olan buydu)