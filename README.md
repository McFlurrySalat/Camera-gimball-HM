# Stativ
Selbst gebautes elektrisch verfahrbares Kamera Stativ, welches unterschiedliche Position im Raum anfahren kann. Dieses Repository enthält des gesamten Code um diesen Projekt zu realiseren.


# 🎥 Stativ Ansteuerung
## Schrittmotoren

## Servo

# Benutzeroberfläche
## Knöpfe

## Webinterface


## 💻 Technologies
- ESP32

# Aufbau Programm
## main.h
setup() von Schrittmotoren, Servos und Interfaces(Knöpfe,Web Interface) **Thomas** bis Donnerstag

## main.c
- Steuerung der Motoren und Servos: Treiber Kommunikation:(https://github.com/Circuit-Digest/Interfacing-TMC2209-Stepper-Motor-Driver-with-Arduino) und PWM Modulation für Servos
- Position Zuordnung für die Motoren
- Intergation der Knöpfe mit Interrupts
- Bildschirm Anzeige
- Web Interface Komunikation (in seperate funktion) siehe: https://esp32io.com/tutorials/esp32-web-server
  
# Libaries
-ESP32Servo.h: servo control
-AccelStepper: control tmc2209 treiber
- WiFi.h
- ArduinoJson.h


## 👥 Team
Developed by:
- **Thomas**  
- **Luis Villar**
- **Maximilian Münzberg**

## ⚖️ License
This project is based on preivous student project under the [MIT License](LICENSE).

---

## 🚀 How to Run (coming soon)
Instructions for building, flashing, and running the project will be added as the system is developed.

