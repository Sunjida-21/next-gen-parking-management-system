#include <Servo.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Servo motor setup
Servo gateServo;         // Servo motor for entry gate
Servo authServo;         // Servo motor for authorized card control
Servo exitGateServo;     // Servo motor for exit gate
Servo extraServo;        // New Servo motor for additional control

// Pin assignments
const int irPin1 = 2;          // IR sensor 1 for entry gate (Pin 2)
const int irPin2 = 3;          // IR sensor 2 for auth control (Pin 3)
const int irPin3 = 4;          // IR sensor 3 for exit gate (Pin 4)
const int newIrPin = 7;        // New IR sensor for additional control (Pin 7)
const int gateServoPin = 16;   // Entry gate servo (Pin 16)
const int authServoPin = 17;   // Auth control servo (Pin 17)
const int exitGateServoPin = 18; // Exit gate servo (Pin 18)
const int extraServoPin = 19;  // New Servo motor 4 (Pin 19)
const int rfidSSPin = 5;       // Entry RFID SS pin (Pin 5)
const int rfidRSTPin = 9;      // Entry RFID RST pin (Pin 9)
const int rfidSSPin2 = 6;      // Exit RFID SS pin (Pin 6)
const int rfidRSTPin2 = 10;    // Exit RFID RST pin (Pin 10)
const int buzzerPin = 8;       // Buzzer (Pin 8)

// Parking slot IR sensors and LCD setup
const int parkingIRPins[4] = {11, 12, 13, 14}; // IR sensor pins for parking slots 1-4
bool parkingStatus[4] = {false, false, false, false};  // Status of each parking slot

LiquidCrystal_I2C lcd(0x27, 20, 4);  // LCD with I2C address 0x27

bool unauthorizedCardScanned = false; // Flag for unauthorized card scan

// List of authorized card UIDs
// Example UIDs only. Replace locally with your own lab test cards.
byte authorizedCards[9][4] = {
  {0xDE, 0xAD, 0x00, 0x01},
  {0xDE, 0xAD, 0x00, 0x02},
  {0xDE, 0xAD, 0x00, 0x03},
  {0xDE, 0xAD, 0x00, 0x04},
  {0xDE, 0xAD, 0x00, 0x05},
  {0xDE, 0xAD, 0x00, 0x06},
  {0xDE, 0xAD, 0x00, 0x07},
  {0xDE, 0xAD, 0x00, 0x08},
  {0xDE, 0xAD, 0x00, 0x09}
};

MFRC522 mfrc522(rfidSSPin, rfidRSTPin);    // Entry RFID reader
MFRC522 mfrc522_2(rfidSSPin2, rfidRSTPin2); // Exit RFID reader

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  mfrc522_2.PCD_Init();

  // Initialize servos
  gateServo.attach(gateServoPin);
  authServo.attach(authServoPin);
  exitGateServo.attach(exitGateServoPin);
  extraServo.attach(extraServoPin);
  gateServo.write(0);
  authServo.write(0);
  exitGateServo.write(0);
  extraServo.write(0);  // Initialize extraServo at 0 degrees (closed)

  // Initialize IR sensors and buzzer
  pinMode(irPin1, INPUT);
  pinMode(irPin2, INPUT);
  pinMode(irPin3, INPUT);
  pinMode(newIrPin, INPUT);  // Initialize new IR sensor
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  // Initialize parking slot IR sensors
  for (int i = 0; i < 4; i++) {
    pinMode(parkingIRPins[i], INPUT);
  }

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 1);
  lcd.print("Welcome To Parking");
  delay(3000);
  lcd.clear();
}

void loop() {
  // Update parking slot status continuously
  bool allSlotsOccupied = true;
  for (int i = 0; i < 4; i++) {
    parkingStatus[i] = digitalRead(parkingIRPins[i]) == LOW;  // LOW means occupied
    if (!parkingStatus[i]) {
      allSlotsOccupied = false; // If any slot is empty, set this flag to false
    }
  }

  // Display parking slots and their statuses on the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("P.Slot: 1 ");
  lcd.print(parkingStatus[0] ? "Occupied" : "Empty");

  lcd.setCursor(0, 1);
  lcd.print("P.Slot: 2 ");
  lcd.print(parkingStatus[1] ? "Occupied" : "Empty");

  lcd.setCursor(0, 2);
  lcd.print("P.Slot: 3 ");
  lcd.print(parkingStatus[2] ? "Occupied" : "Empty");

  lcd.setCursor(0, 3);
  lcd.print("P.Slot: 4 ");
  lcd.print(parkingStatus[3] ? "Occupied" : "Empty");

  delay(500);  // Adjusted for real-time slot updates

  // Entry gate logic, only if not all slots are occupied
  if (!allSlotsOccupied) {
    int irValue1 = digitalRead(irPin1);
    if (irValue1 == LOW) {
      gateServo.write(90);
      delay(300);

      while (true) {
        if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
          if (isAuthorized(mfrc522.uid.uidByte)) {
            digitalWrite(buzzerPin, LOW);
            authServo.write(90);
            gateServo.write(0);
            delay(200);
            break;
          } else {
            digitalWrite(buzzerPin, HIGH);
            gateServo.write(0);
            unauthorizedCardScanned = true;
          }
          mfrc522.PICC_HaltA();
        }
      }
    }
  }

  // Close authServo if IR module 2 detects an object
  int irValue2 = digitalRead(irPin2);
  if (irValue2 == LOW) {
    authServo.write(0);
  }

  // Exit gate logic
  int irValue3 = digitalRead(irPin3);
  if (irValue3 == LOW) {
    exitGateServo.write(90);
    delay(300);

    while (true) {
      if (mfrc522_2.PICC_IsNewCardPresent() && mfrc522_2.PICC_ReadCardSerial()) {
        if (isAuthorized(mfrc522_2.uid.uidByte)) {
          digitalWrite(buzzerPin, LOW);
          exitGateServo.write(0);
          extraServo.write(90);  // Open Servo Motor 4 if authorized card is detected
          break;
        } else {
          digitalWrite(buzzerPin, HIGH);  // Buzzer rings on unauthorized card
          exitGateServo.write(0);
          extraServo.write(0);  // Keep Servo Motor 4 closed
          unauthorizedCardScanned = true;
        }
        mfrc522_2.PICC_HaltA();
      }
    }
  }

  // Handle unauthorized card scan by keeping the buzzer on until an authorized card is scanned
  if (unauthorizedCardScanned) {
    if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      if (isAuthorized(mfrc522.uid.uidByte)) {
        digitalWrite(buzzerPin, LOW);  // Stop the buzzer
        extraServo.write(90);  // Open Servo Motor 4 on authorized scan
        delay(2000);
        unauthorizedCardScanned = false;
      }
      mfrc522.PICC_HaltA();
    }
  }

  // New IR module control for extraServo
  if (digitalRead(newIrPin) == LOW && extraServo.read() == 90) {
    delay(300);  // Wait for 3 seconds before closing
    extraServo.write(0);  // Close extraServo
  }

  delay(100);  // Small delay to avoid rapid loop cycles
}

// Function to check if the scanned card is authorized
bool isAuthorized(byte *uid) {
  for (int i = 0; i < 9; i++) {
    bool match = true;
    for (int j = 0; j < 4; j++) {
      if (uid[j] != authorizedCards[i][j]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}
