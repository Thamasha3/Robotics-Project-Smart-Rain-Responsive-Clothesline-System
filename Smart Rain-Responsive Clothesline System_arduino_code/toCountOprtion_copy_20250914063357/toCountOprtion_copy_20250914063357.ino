#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// Pin Define
const int rainSensorPin = 2;    // Rain sensor
const int irCounterPin = 5;     // Cloth counter IR sensor
const int motorPin1 = 8;        // L298N IN1
const int motorPin2 = 9;        // L298N IN2

// LCD Setup
LiquidCrystal_I2C lcd(0x27,16,2);

// Keypad Setup (4x3)
const byte ROWS = 4; 
const byte COLS = 3; 
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
byte rowPins[ROWS] = {A0, A1, A2, A3};
byte colPins[COLS] = {6, 7, 10};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Variables
int setClothCount = 0;
int currentCount = 0;
bool clothCountSet = false;

bool lastIRState = HIGH;
unsigned long lastIRTime = 0;
const unsigned long debounceDelay = 50; // 50ms debounce

// Motor delay control
bool motorRunning = false;
unsigned long motorStopTime = 0;

void setup() {
  pinMode(rainSensorPin, INPUT);
  pinMode(irCounterPin, INPUT);
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Enter Cloths:");

  Serial.begin(9600);
  motorStop(); // Initial motor stop
}

void loop() {
  // Keypad input for setting cloth count
  if (!clothCountSet) {
    char key = keypad.getKey();
    if (key) {
      if (key >= '0' && key <= '9') {
        int tempCount = setClothCount * 10 + (key - '0'); // Enter multi-digit number
        if (tempCount <= 5) {
          setClothCount = tempCount;
          lcd.setCursor(0,1);
          lcd.print("     ");
          lcd.setCursor(0,1);
          lcd.print(setClothCount);
        } else {
          lcd.setCursor(0,1);
          lcd.print("Limit Exceeded");
          delay(1000);
          lcd.setCursor(0,1);
          lcd.print("              ");
        }
      } else if (key == '#') {
        if (setClothCount > 0) {
          clothCountSet = true;
          currentCount = 0;
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Cloths Set: ");
          lcd.print(setClothCount);
          delay(500);
        }
      }
    }
  }

  // Read rain sensor
  bool rainDetected = digitalRead(rainSensorPin) == LOW;

  // Forward motor when rain detected
  if (rainDetected && clothCountSet) {
    checkIR(true); // forward direction
    if (currentCount < setClothCount) {
      motorForward();
      motorRunning = true;
      motorStopTime = 0; // reset stop timer
    } else if (motorRunning) {
      motorStopTime = millis();
      motorRunning = false;
    }
  }

  // Reverse motor when rain stops
  if (!rainDetected && clothCountSet && currentCount > 0) {
    checkIR(false); // reverse direction
    if (currentCount > 0) {   //blaaaaaaaaaaaaaaaaaaaaaaaa
      motorReverse();
      motorRunning = true;
      motorStopTime = 0; // reset stop timer
    } else if (motorRunning) {
      motorStopTime = millis();
      motorRunning = false;
    }
  }

  // Motor stop delay (non-blocking)//stop space//////////////////////////////mekaaa
  if (!motorRunning && motorStopTime > 0 && millis() - motorStopTime >= 1500) {
    motorStop();
    motorStopTime = 0;
  }
}

// IR sensor counting with debounce
// IR sensor counting with debounce + extra delay for reverse
void checkIR(bool forward) {
  bool irState = digitalRead(irCounterPin);
  unsigned long currentTime = millis();

  // Debounce check
  if (irState != lastIRState && (currentTime - lastIRTime) > debounceDelay) {
    lastIRTime = currentTime;
    lastIRState = irState;

    if (irState == LOW) { // Falling edge detected
      if (forward) {
        // Forward: increase count until it reaches target
        if (currentCount < setClothCount) {
          currentCount++;
          Serial.print("Forward Count: ");
          Serial.println(currentCount);
        }
      } else {
        // Reverse: decrease count until 0
        if (currentCount > 0) {
          currentCount--;
          Serial.print("Reverse Count: ");
          Serial.println(currentCount);

          // Extra delay for reverse (non-blocking style)
          unsigned long reverseDelay = 1000; // 1 second extra delay
          while (millis() - currentTime < reverseDelay) {
            // do nothing, just wait without blocking main loop too much
          }
        }
      }

      // Update LCD
      lcd.setCursor(0,1);
      lcd.print("Count: ");
      lcd.print(currentCount);
      lcd.print("   "); // clear extra digits
    }
  }
}



// Motor functions
void motorForward() {
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
}

void motorReverse() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
}

void motorStop() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  Serial.println("Motor Stopped");
}