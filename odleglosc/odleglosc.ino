#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Piny czujnika ---
const int TRIG_PIN = 5;
const int ECHO_PIN = 4;

// --- LED ---
const int LED_PIN = 3;

// --- Przycisk ---
const int BTN_PIN = 7;

// --- Minimalna odleglosc ---
const int MIN_DIST_CM = 20;

// Tryby jednostek
enum UnitMode { MODE_CM = 0, MODE_MM, MODE_INCH };
UnitMode currentMode = MODE_CM;

// Do debouncowania
bool lastStableState = HIGH;
bool lastReading = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40;


// -----------------------------------------
long measureDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.0343 / 2;
}
// -----------------------------------------

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  pinMode(BTN_PIN, INPUT_PULLUP);

  lcd.setCursor(0, 0);
  lcd.print("Pomiar odleglosci");
  delay(1000);
}


// -----------------------------------------
// POPRAWIONA OBSŁUGA PRZYCISKU
// -----------------------------------------
void checkButton() {
  bool reading = digitalRead(BTN_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
    lastReading = reading;
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != lastStableState) {
      lastStableState = reading;

      // ZMIANA TRYBU PRZY NACIŚNIĘCIU (LOW)
      if (lastStableState == LOW) {
        currentMode = (UnitMode)((currentMode + 1) % 3);
      }
    }
  }
}
// -----------------------------------------


void loop() {
  checkButton();

  long distanceCm = measureDistanceCm();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Odleglosc:");

  lcd.setCursor(0, 1);

  if (distanceCm < 0) {
    lcd.print("Brak odczytu");
  } else {
    switch (currentMode) {

      case MODE_CM:
        lcd.print(distanceCm);
        lcd.print(" cm");
        break;

      case MODE_MM:
        lcd.print(distanceCm * 10);
        lcd.print(" mm");
        break;

      case MODE_INCH:
        lcd.print(distanceCm / 2.54, 2);
        lcd.print(" in");
        break;
    }
  }

  // LED reaguje zawsze na cm!
  if (distanceCm > 0 && distanceCm < MIN_DIST_CM) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  delay(80);
}