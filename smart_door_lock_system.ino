#include <Keypad.h>
#include <LiquidCrystal.h>

// Pin assignments matching the Tinkercad circuit (Smashing Krunk)
// LCD 16x2: RS=7, ENA=6, DB4=5, DB5=4, DB6=3, DB7=2
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Keypad wired to A0-A3 (rows) and D8-D11 (cols)
byte rowPins[ROWS] = {A0, A1, A2, A3};
byte colPins[COLS] = {8, 9, 10, 11};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int LOCK_MOTOR_PIN = 13;  // M1: DC Motor lock actuator
const int RED_LED_PIN = A4;     // D1: Red LED (via R1 1k resistor)
const int BUZZER_PIN = A5;      // PIEZO1: Piezo buzzer

const String PASSWORD = "1234";
const byte MAX_INPUT_LEN = 12;
String input = "";

void showPrompt() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
  lcd.setCursor(0, 1);
}

void beepKey() {
  tone(BUZZER_PIN, 1200, 60);
}

void playSuccessTone() {
  tone(BUZZER_PIN, 1000, 150);
  delay(160);
  tone(BUZZER_PIN, 1500, 250);
  delay(260);
}

void playErrorTone() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(RED_LED_PIN, HIGH);
    tone(BUZZER_PIN, 400, 200);
    delay(250);
    digitalWrite(RED_LED_PIN, LOW);
    delay(150);
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(LOCK_MOTOR_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LOCK_MOTOR_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  lcd.begin(16, 2);
  showPrompt();
  Serial.println("Enter Password then press #");
}

void loop() {
  char key = keypad.getKey();

  if (key == NO_KEY) {
    return;
  }

  beepKey();
  Serial.println(key);

  if (key == '#') {
    if (input == PASSWORD) {
      Serial.println("Access Granted");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Access Granted!");
      lcd.setCursor(0, 1);
      lcd.print("Door Unlocked");

      playSuccessTone();
      digitalWrite(LOCK_MOTOR_PIN, HIGH);
      delay(3000);
      digitalWrite(LOCK_MOTOR_PIN, LOW);
    } else {
      Serial.println("Wrong Password");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Wrong Password!");
      lcd.setCursor(0, 1);
      lcd.print("Try Again");

      playErrorTone();
      delay(1000);
    }

    input = "";
    showPrompt();
  } else if (key == '*') {
    input = "";
    Serial.println("Cleared");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Input Cleared");
    delay(600);
    showPrompt();
  } else if (input.length() < MAX_INPUT_LEN) {
    input += key;
    lcd.print('*');
  }
}
