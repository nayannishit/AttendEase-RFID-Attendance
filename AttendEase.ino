#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// RFID pins
#define SS_PIN D8
#define RST_PIN D0

// LED & Buzzer pins (Conflict-free pins)
#define GREEN_LED D3    // Green LED (+) -> D3, (-) -> GND (via 220 ohm resistor)
#define RED_LED 3       // Red LED (+) -> RX (GPIO3), (-) -> GND (via 220 ohm resistor)
#define BUZZER D4       // Buzzer (+) -> D4, (-) -> GND

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

MFRC522 rfid(SS_PIN, RST_PIN);
Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

// Duplicate scan time (55 minutes)
const unsigned long WAIT_TIME = 55UL * 60UL * 1000UL;

// Maximum cards stored
const int MAX_CARDS = 50;

String cardUID[MAX_CARDS];
unsigned long lastScan[MAX_CARDS];
int cardCount = 0;

// --- Visual & Audio Feedback Functions ---
void registeredFeedback() {
  digitalWrite(GREEN_LED, HIGH);
  
  // 1 Beep for Registered
  digitalWrite(BUZZER, HIGH);
  delay(200);
  digitalWrite(BUZZER, LOW);
  
  delay(1300); // Green LED stays ON while message shows
  digitalWrite(GREEN_LED, LOW);
}

void invalidFeedback() {
  digitalWrite(RED_LED, HIGH);
  
  // 2 Beeps for Invalid
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(150);
    digitalWrite(BUZZER, LOW);
    delay(150);
  }
  
  delay(1000); // Red LED stays ON while message shows
  digitalWrite(RED_LED, LOW);
}

void showMessage(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 18);
  display.println(line1);

  display.setCursor(0, 35);
  display.println(line2);

  display.display();
}

String getCardUID() {
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }
    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();
  return uid;
}

void processCard(String uid) {
  unsigned long currentTime = millis();

  for (int i = 0; i < cardCount; i++) {
    if (cardUID[i] == uid) {
      if (currentTime - lastScan[i] < WAIT_TIME) {
        showMessage("INVALID CARD",
                    "Already Registered");
        Serial.println("INVALID: " + uid);
        invalidFeedback(); // Red LED + 2 Beeps
        return;
      }

      // More than 55 minutes passed
      lastScan[i] = currentTime;

      showMessage("REGISTERED",
                  "Successfully!");
      Serial.println("REGISTERED AGAIN: " + uid);
      registeredFeedback(); // Green LED + 1 Beep
      return;
    }
  }

  // First scan of a new card
  if (cardCount < MAX_CARDS) {
    cardUID[cardCount] = uid;
    lastScan[cardCount] = currentTime;
    cardCount++;

    showMessage("REGISTERED",
                "Successfully!");
    Serial.println("NEW CARD REGISTERED: " + uid);
    registeredFeedback(); // Green LED + 1 Beep

  } else {
    showMessage("ERROR",
                "Memory Full!");
    invalidFeedback(); // Red LED + 2 Beeps
  }
}

void setup() {
  // SERIAL_TX_ONLY allows RX (GPIO3) to safely control Red LED
  Serial.begin(115200, SERIAL_8N1, SERIAL_TX_ONLY);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  SPI.begin();
  rfid.PCD_Init();

  Wire.begin(D2, D1);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true);
  }

  showMessage("Welcome to",
              "AttendEase!");
  delay(2500);

  showMessage("Tap Your Card",
              "Waiting...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String uid = getCardUID();
  Serial.println("Card UID: " + uid);

  processCard(uid);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);

  showMessage("Tap Your Card",
              "Waiting...");
}