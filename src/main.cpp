#include <Arduino.h>
#include <IRremote.hpp>
#include <LiquidCrystal_I2C.h>

// --- Konfigurasi Pin ---
const int RECV_PIN = 2; 
const int LED_PIN = 3;   // LED 1
const int LED_2_PIN = 5; // LED 2

// --- Nilai command tombol remote Wokwi ---
#define CMD_KEY_1 0x30 // Tombol "1" untuk NEXT
#define CMD_KEY_2 0x18 // Tombol "2" untuk PREVIOUS

// --- Data Pembalap MotoGP ---
String tim[] = {"Ducati Lenovo", "Repsol Honda", "Monster Yamaha", "Red Bull KTM", "Aprilia Racing"};
String nama[] = {"F. Bagnaia", "Marc Marquez", "F. Quartararo", "Brad Binder", "Aleix Espargaro"};
int currentIndex = 0; // Penanda urutan data
int totalData = 5;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Fungsi untuk memperbarui tampilan LCD agar kode lebih rapi
void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Tim: " + tim[currentIndex]);
  lcd.setCursor(0, 1);
  lcd.print(nama[currentIndex]);
  
  Serial.print("Menampilkan: ");
  Serial.println(nama[currentIndex]);
}

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);
  
  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_2_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();
  
  // Tampilan Awal
  updateDisplay();
}

void loop() {
  if (IrReceiver.decode()) {
    uint16_t command = IrReceiver.decodedIRData.command;

    // --- Logika Tombol 1 (NEXT) ---
    if (command == CMD_KEY_1) {
      currentIndex++; 
      if (currentIndex >= totalData) currentIndex = 0; // Kembali ke awal jika sudah data terakhir
      
      updateDisplay();
      
      // Efek LED 1 Berkedip 4x
      for (int i = 0; i < 4; i++) {
        digitalWrite(LED_PIN, HIGH); delay(100);
        digitalWrite(LED_PIN, LOW); delay(100);
      }
    }

    // --- Logika Tombol 2 (PREVIOUS) ---
    else if (command == CMD_KEY_2) {
      currentIndex--;
      if (currentIndex < 0) currentIndex = totalData - 1; // Ke data terakhir jika mundur dari awal
      
      updateDisplay();

      // Efek LED 2 Menyala 1 detik
      digitalWrite(LED_2_PIN, HIGH);
      delay(1000);
      digitalWrite(LED_2_PIN, LOW);
    }

    IrReceiver.resume();
  }
}
