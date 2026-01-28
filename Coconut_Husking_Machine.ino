#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcdDisplay(0x27, 16, 2);

// Pin Definitions
#define SERVO_GUIDE_PIN   9
#define IR_DETECT_PIN     12
#define LED_READY_PIN     2
#define LED_PROCESS_PIN   4
#define BUZZER_PIN        5

//Object
Servo guideArmServo;

// Variables
int totalCoconutCount = 0;
bool previousIRState = HIGH;

void setup() {

  pinMode(IR_DETECT_PIN, INPUT);
  pinMode(LED_READY_PIN, OUTPUT);
  pinMode(LED_PROCESS_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  guideArmServo.attach(SERVO_GUIDE_PIN);
  guideArmServo.write(0);   // Home position

  lcdDisplay.begin();
  lcdDisplay.backlight();

  lcdDisplay.setCursor(0, 0);
  lcdDisplay.print("Coconut Husking");
  lcdDisplay.setCursor(0, 1);
  lcdDisplay.print("System Ready");
  delay(2000);
  lcdDisplay.clear();

  digitalWrite(LED_READY_PIN, HIGH);
  digitalWrite(LED_PROCESS_PIN, LOW);
}

void loop() {

  startHuskingProcess();
  waitAndCountCoconut();

  delay(1500);   // Delay before next cycle
}

// Process Function
void startHuskingProcess() {

  lcdDisplay.clear();
  lcdDisplay.setCursor(0, 0);
  lcdDisplay.print("PROCESS START");

  digitalWrite(LED_READY_PIN, LOW);
  digitalWrite(LED_PROCESS_PIN, HIGH);

  guideArmServo.write(60);    // Guide coconut
  delay(3000);               // External motor runs
  guideArmServo.write(0);     // Release coconut

  digitalWrite(LED_PROCESS_PIN, LOW);
  digitalWrite(LED_READY_PIN, HIGH);

  lcdDisplay.clear();
  lcdDisplay.setCursor(0, 0);
  lcdDisplay.print("PROCESS DONE");

  tone(BUZZER_PIN, 1000);
  delay(300);
  noTone(BUZZER_PIN);
}

//Count function
void waitAndCountCoconut() {

  while (true) {

    bool currentIRState = digitalRead(IR_DETECT_PIN);

    // IR sensor ACTIVE LOW
    if (previousIRState == HIGH && currentIRState == LOW) {

      totalCoconutCount++;

      lcdDisplay.setCursor(0, 1);
      lcdDisplay.print("COUNT: ");
      lcdDisplay.print(totalCoconutCount);
      lcdDisplay.print("   ");

      delay(500);   // Debounce
      break;
    }

    previousIRState = currentIRState;
  }
}