#include <RH_ASK.h>
#include <SPI.h> 

// TX Pin: 12 (RF Verici DATA)
RH_ASK driver(2000, 11, 12); 

const int BUTON_PIN = 2; // Şoförün basacağı buton D2 pininde
const char* AMBULANS_KODU = "12_ABC_345"; 

void setup() {
  Serial.begin(9600);
  
  // Butonu giriş olarak ayarla ve dahili direnci aktif et (Pull-up)
  // Bu sayede butonun bir ucunu D2'ye, diğer ucunu GND'ye bağlaman yeterli olur.
  pinMode(BUTON_PIN, INPUT_PULLUP);
  
  if (!driver.init()) {
    Serial.println("RF Verici baslatilamadi!");
  } else {
    Serial.println("Buton Kontrollü Ambulans Ünitesi Hazir.");
  }
}

void loop() {
  // Butona basıldığında (INPUT_PULLUP kullanıldığı için basılınca LOW döner)
  if (digitalRead(BUTON_PIN) == LOW) {
    
    // Mesajı gönder
    driver.send((uint8_t*)AMBULANS_KODU, strlen(AMBULANS_KODU));
    driver.waitPacketSent();
    
    Serial.println("Butona Basildi: VIP Sinyali Yayinlaniyor...");
    
    // Sinyaller arasında çok küçük bir bekleme (alıcıyı yormamak için)
    delay(500); 
  }
}