#include <LiquidCrystal.h>

// LCD pin configuration: RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

const int buzzerPin = 3; // Buzzer connected to pin 8

unsigned long previousMillis = 0; 
unsigned long countdownMillis = 0;
int countdown = 60; // countdown duration (in seconds)
int initialCountdown = 15; // store original countdown value
bool buzzerActivated = false;

int seconds = 0, minutes = 0, hours = 0; // simulated real-time clock

void setup() {
  lcd.begin(16, 2);          // Initialize 16x2 LCD
  pinMode(buzzerPin, OUTPUT);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();
}

void loop() {
  unsigned long currentMillis = millis();

  // ---- Real Time Update ----
  if (currentMillis - previousMillis >= 1000) {
    previousMillis = currentMillis;
    seconds++;

    if (seconds >= 60) {
      seconds = 0;
      minutes++;
      if (minutes >= 60) {
        minutes = 0;
        hours++;
        if (hours >= 24) hours = 0;
      }
    }

    // Display the simulated time
    lcd.setCursor(0, 0);
    lcd.print("Time: ");
    if (hours < 10) lcd.print("0");
    lcd.print(hours);
    lcd.print(":");
    if (minutes < 10) lcd.print("0");
    lcd.print(minutes);
    lcd.print(":");
    if (seconds < 10) lcd.print("0");
    lcd.print(seconds);
  }

  // ---- Countdown Logic ----
  if (countdown > 0 && currentMillis - countdownMillis >= 1000) {
    countdownMillis = currentMillis;
    countdown--;
  }

  // ---- Display Countdown ----
  lcd.setCursor(0, 1);
  lcd.print("Timer: ");
  if (countdown > 0) {
    lcd.print(countdown);
    lcd.print("s   ");
  } else {
    lcd.print("Done!     ");
    if (!buzzerActivated) {
      buzzerActivated = true;
      tone(buzzerPin, 1000);  // Buzz for 2 seconds
      delay(2000);
      noTone(buzzerPin);
      
      //  Reset countdown and buzzer flag
      countdown = initialCountdown;
      buzzerActivated = false;
      lcd.clear(); // Clear display before restarting
    }
  }
}
