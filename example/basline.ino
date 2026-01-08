#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include <AccelStepper.h>
#include <Servo.h>

// -------------------------------
// PIN-Zuweisungen für Stepper
// -------------------------------
#define STEPPER1_STEP_PIN  12
#define STEPPER1_DIR_PIN   14
#define STEPPER2_STEP_PIN  27
#define STEPPER2_DIR_PIN   26
#define STEPPER3_STEP_PIN  25
#define STEPPER3_DIR_PIN   33

// -------------------------------
// PIN-Zuweisungen für Servos
// -------------------------------
#define SERVO1_PIN  4
#define SERVO2_PIN  16
#define SERVO3_PIN  17

// -------------------------------
// PIN-Zuweisungen für Knöpfe (je 2 pro Motor/Servo)
// -------------------------------
// Stepper 1
#define BTN_STEPPER1_CW   32
#define BTN_STEPPER1_CCW  35
// Stepper 2
#define BTN_STEPPER2_CW   34
#define BTN_STEPPER2_CCW  39
// Stepper 3
#define BTN_STEPPER3_CW   36
#define BTN_STEPPER3_CCW  15
// Servo 1
#define BTN_SERVO1_CW     2
#define BTN_SERVO1_CCW    0
// Servo 2
#define BTN_SERVO2_CW     18
#define BTN_SERVO2_CCW    19
// Servo 3
#define BTN_SERVO3_CW     21
#define BTN_SERVO3_CCW    22

// -------------------------------
// Globale Objekte
// -------------------------------
extern AccelStepper stepper1;
extern AccelStepper stepper2;
extern AccelStepper stepper3;
extern Servo servo1;
extern Servo servo2;
extern Servo servo3;

// -------------------------------
// Timer
// -------------------------------
extern hw_timer_t *stepperTimer;
extern portMUX_TYPE timerMux;

// -------------------------------
// Setup-Funktionen
// -------------------------------
void setupSteppers();
void setupServos();
void setupTimer();
void setupButtons();

// -------------------------------
// Richtungsfunktionen
// -------------------------------
void stepper1_CW();
void stepper1_CCW();
void stepper2_CW();
void stepper2_CCW();
void stepper3_CW();
void stepper3_CCW();

void servo1_CW();
void servo1_CCW();
void servo2_CW();
void servo2_CCW();
void servo3_CW();
void servo3_CCW();

#endif

#include "main.h"

// -------------------------------
// Globale Objekte
// -------------------------------
AccelStepper stepper1(AccelStepper::DRIVER, STEPPER1_STEP_PIN, STEPPER1_DIR_PIN);
AccelStepper stepper2(AccelStepper::DRIVER, STEPPER2_STEP_PIN, STEPPER2_DIR_PIN);
AccelStepper stepper3(AccelStepper::DRIVER, STEPPER3_STEP_PIN, STEPPER3_DIR_PIN);

Servo servo1;
Servo servo2;
Servo servo3;

hw_timer_t *stepperTimer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

// -------------------------------
// Interne Zustände
// -------------------------------
volatile int servo1Angle = 90;
volatile int servo2Angle = 90;
volatile int servo3Angle = 90;

// -------------------------------
// Timer Interrupt
// -------------------------------
void IRAM_ATTR onStepperTimer() {
  portENTER_CRITICAL_ISR(&timerMux);
  stepper1.run();
  stepper2.run();
  stepper3.run();

  // Servos auf aktuelle Positionen setzen
  servo1.write(servo1Angle);
  servo2.write(servo2Angle);
  servo3.write(servo3Angle);
  portEXIT_CRITICAL_ISR(&timerMux);
}

// -------------------------------
// Richtungsfunktionen Stepper
// -------------------------------
void stepper1_CW()  { stepper1.moveTo(stepper1.currentPosition() + 200); }
void stepper1_CCW() { stepper1.moveTo(stepper1.currentPosition() - 200); }

void stepper2_CW()  { stepper2.moveTo(stepper2.currentPosition() + 200); }
void stepper2_CCW() { stepper2.moveTo(stepper2.currentPosition() - 200); }

void stepper3_CW()  { stepper3.moveTo(stepper3.currentPosition() + 200); }
void stepper3_CCW() { stepper3.moveTo(stepper3.currentPosition() - 200); }

// -------------------------------
// Richtungsfunktionen Servos
// -------------------------------
void servo1_CW()  { if (servo1Angle < 180) servo1Angle += 5; }
void servo1_CCW() { if (servo1Angle > 0)   servo1Angle -= 5; }

void servo2_CW()  { if (servo2Angle < 180) servo2Angle += 5; }
void servo2_CCW() { if (servo2Angle > 0)   servo2Angle -= 5; }

void servo3_CW()  { if (servo3Angle < 180) servo3Angle += 5; }
void servo3_CCW() { if (servo3Angle > 0)   servo3Angle -= 5; }

// -------------------------------
// ISR für Button Interrupts
// -------------------------------
void IRAM_ATTR isr_stepper1_CW()  { stepper1_CW(); }
void IRAM_ATTR isr_stepper1_CCW() { stepper1_CCW(); }

void IRAM_ATTR isr_stepper2_CW()  { stepper2_CW(); }
void IRAM_ATTR isr_stepper2_CCW() { stepper2_CCW(); }

void IRAM_ATTR isr_stepper3_CW()  { stepper3_CW(); }
void IRAM_ATTR isr_stepper3_CCW() { stepper3_CCW(); }

void IRAM_ATTR isr_servo1_CW()  { servo1_CW(); }
void IRAM_ATTR isr_servo1_CCW() { servo1_CCW(); }

void IRAM_ATTR isr_servo2_CW()  { servo2_CW(); }
void IRAM_ATTR isr_servo2_CCW() { servo2_CCW(); }

void IRAM_ATTR isr_servo3_CW()  { servo3_CW(); }
void IRAM_ATTR isr_servo3_CCW() { servo3_CCW(); }

// -------------------------------
// Setup
// -------------------------------
void setupSteppers() {
  stepper1.setMaxSpeed(1000);
  stepper1.setAcceleration(200);

  stepper2.setMaxSpeed(1000);
  stepper2.setAcceleration(200);

  stepper3.setMaxSpeed(1000);
  stepper3.setAcceleration(200);
}

void setupServos() {
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo3.attach(SERVO3_PIN);
}

void setupTimer() {
  stepperTimer = timerBegin(0, 80, true);           // 1 µs pro Tick
  timerAttachInterrupt(stepperTimer, &onStepperTimer, true);
  timerAlarmWrite(stepperTimer, 1000, true);        // 1 ms Zyklus
  timerAlarmEnable(stepperTimer);
}

void setupButtons() {
  // Alle Knöpfe als INPUT_PULLUP konfigurieren
  pinMode(BTN_STEPPER1_CW, INPUT_PULLUP);
  pinMode(BTN_STEPPER1_CCW, INPUT_PULLUP);
  pinMode(BTN_STEPPER2_CW, INPUT_PULLUP);
  pinMode(BTN_STEPPER2_CCW, INPUT_PULLUP);
  pinMode(BTN_STEPPER3_CW, INPUT_PULLUP);
  pinMode(BTN_STEPPER3_CCW, INPUT_PULLUP);
  pinMode(BTN_SERVO1_CW, INPUT_PULLUP);
  pinMode(BTN_SERVO1_CCW, INPUT_PULLUP);
  pinMode(BTN_SERVO2_CW, INPUT_PULLUP);
  pinMode(BTN_SERVO2_CCW, INPUT_PULLUP);
  pinMode(BTN_SERVO3_CW, INPUT_PULLUP);
  pinMode(BTN_SERVO3_CCW, INPUT_PULLUP);

  // Interrupts anlegen (fallende Flanke)
  attachInterrupt(digitalPinToInterrupt(BTN_STEPPER1_CW),  isr_stepper1_CW,  FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_STEPPER1_CCW), isr_stepper1_CCW, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_STEPPER2_CW),  isr_stepper2_CW,  FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_STEPPER2_CCW), isr_stepper2_CCW, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_STEPPER3_CW),  isr_stepper3_CW,  FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_STEPPER3_CCW), isr_stepper3_CCW, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_SERVO1_CW),    isr_servo1_CW,    FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_SERVO1_CCW),   isr_servo1_CCW,   FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_SERVO2_CW),    isr_servo2_CW,    FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_SERVO2_CCW),   isr_servo2_CCW,   FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_SERVO3_CW),    isr_servo3_CW,    FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_SERVO3_CCW),   isr_servo3_CCW,   FALLING);
}

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Multi-Motor mit Taster-Interrupts und Timer");

  setupSteppers();
  setupServos();
  setupButtons();
  setupTimer();
}

void loop() {
  // Hauptloop bleibt leer – alles läuft über Interrupts
}
