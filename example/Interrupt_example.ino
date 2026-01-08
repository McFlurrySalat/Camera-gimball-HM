const int buttonPin = 2; // Pin für den Schalter
const int ledPin = 13; // Pin für die LED
volatile int buttonState = 0; // Variable für den Schalterzustand
void setup() {
   pinMode(ledPin, OUTPUT); // LED-Pin als Ausgang
   pinMode(buttonPin, INPUT); // Schalter-Pin als Eingang
   attachInterrupt(digitalPinToInterrupt(buttonPin), pin_ISR, CHANGE); // Interrupt einrichten
}
void loop() {
   // Hauptschleife bleibt leer, da der Interrupt die Arbeit übernimmt
}
void pin_ISR() {
   buttonState = digitalRead(buttonPin); // Schalterzustand lesen
   digitalWrite(ledPin, buttonState); // LED entsprechend steuern
}
