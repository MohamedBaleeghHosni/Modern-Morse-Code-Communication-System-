#include <RH_ASK.h>
#include <SPI.h> // Required for RadioHead
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

RH_ASK driver(2000, 11, 12); // Speed, RX, TX

// Output pins
const int dotLedPin = 4;
const int dashLedPin = 7;
const int buzzerPin = 3;

LiquidCrystal_I2C lcd(0x27, 16, 2);

String currentMorseSequence = "";
String message = "";

struct MorseCode {
  char character;
  const char* code;
};

const MorseCode morseTable[] = {
  {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
  {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
  {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
  {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
  {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
  {'Z', "--.."}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
  {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
  {'0', "-----"}
};

unsigned long lastSignalTime = 0;

void setup() {
  Serial.begin(9600);
  if (!driver.init()) {
    Serial.println("RF driver init failed");
  }

  pinMode(dotLedPin, OUTPUT);
  pinMode(dashLedPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Waiting...");
}

void loop() {
  uint8_t buf[1];
  uint8_t buflen = sizeof(buf);

  if (driver.recv(buf, &buflen)) {
    char signal = (char)buf[0];
    lastSignalTime = millis();

    if (signal == '.' || signal == '-') {
      currentMorseSequence += signal;
      flashSignal(signal);
      Serial.print("Received: ");
      Serial.println(signal);
    } else if (signal == ' ') {
      processMorseSequence();
      message += ' ';
      Serial.println("Received: (space)");
    } else if (signal == 'C') {
      currentMorseSequence = "";
      Serial.println("Received: CLEAR");
    }

    updateDisplay();
  }

  // Decode after timeout
  if (currentMorseSequence.length() > 0 && millis() - lastSignalTime > 1000) {
    processMorseSequence();
    updateDisplay();
  }
}

void flashSignal(char signal) {
  int duration = (signal == '.') ? 200 : 400;
  int ledPin = (signal == '.') ? dotLedPin : dashLedPin;

  digitalWrite(ledPin, HIGH);
  digitalWrite(buzzerPin, HIGH);
  delay(duration);
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);
}

void processMorseSequence() {
  char translatedChar = morseToChar(currentMorseSequence);
  if (translatedChar != '\0') {
    message += translatedChar;
  }
  currentMorseSequence = "";
}

char morseToChar(String morseSequence) {
  for (unsigned int i = 0; i < sizeof(morseTable) / sizeof(morseTable[0]); i++) {
    if (morseSequence == morseTable[i].code) {
      return morseTable[i].character;
    }
  }
  return '\0'; // Unknown sequence
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(message.length() > 16 ? message.substring(message.length() - 16) : message);
  lcd.setCursor(0, 1);
  lcd.print("Morse: " + currentMorseSequence);
}
