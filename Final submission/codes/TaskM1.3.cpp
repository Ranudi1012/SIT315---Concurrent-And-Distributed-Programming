//
/*
  Analog input, analog output, serial output

  Reads an analog input pin, maps the result to a
  range from 0 to 255  and uses the result to set
  the pulsewidth modulation (PWM) of an output
  pin.  Also prints the results to the serial
  monitor.

  The circuit:
  * potentiometer connected to analog pin 0.
    Center pin of the potentiometer goes to the
    analog pin. side pins of the potentiometer go
    to +5V and ground
  * LED connected from digital pin 9 to ground

*/

//
// === SIT315 – M1QP 3/4: Advanced Multi-Sensor System with PCI ===
// PCI-based interrupt demo using D8 and D9 (PCINT0 & PCINT1)
// LED turns ON when either button is pressed
// Serial Monitor logs all pin state transitions
//

// --- Pin Definitions ---
const int buttonPin1 = 8;     // D8 = PCINT0 = PB0
const int buttonPin2 = 9;     // D9 = PCINT1 = PB1
const int ledPin     = 7;     // LED connected to D7

// --- State Tracking ---
volatile bool pinChanged = false;   // Flag set by ISR
volatile bool pin8State = false;    // Last known state of D8
volatile bool pin9State = false;    // Last known state of D9

void setup() {
  // --- Pin Modes ---
  pinMode(buttonPin1, INPUT);   // External pull-down resistor required
  pinMode(buttonPin2, INPUT);
  pinMode(ledPin, OUTPUT);

  // --- Serial Monitor Setup ---
  Serial.begin(9600);
  Serial.println("PCI Interrupt Demo Initialized. Monitoring D8 and D9...");

  // --- Enable PCI for PORTB (D8–D13 = PCINT0–PCINT7) ---
  PCICR |= (1 << PCIE0);         // Enable pin change interrupt for group PCINT[7:0]
  PCMSK0 |= (1 << PCINT0);       // Enable interrupt on D8 (PCINT0)
  PCMSK0 |= (1 << PCINT1);       // Enable interrupt on D9 (PCINT1)

  // --- Read Initial States ---
  pin8State = digitalRead(buttonPin1);
  pin9State = digitalRead(buttonPin2);
}

// --- ISR: Shared Pin Change Interrupt Handler for D8 and D9 ---
ISR(PCINT0_vect) {
  pinChanged = true;  // Set flag only — ISR remains non-blocking
}

// --- Function: Detect and Report Pin State Changes ---
void checkPinStateChanges() {
  bool newPin8 = digitalRead(buttonPin1);
  bool newPin9 = digitalRead(buttonPin2);

  // Check D8
  if (newPin8 != pin8State) {
    pin8State = newPin8;
    printState("D8 (PCINT0)", newPin8);
  }

  // Check D9
  if (newPin9 != pin9State) {
    pin9State = newPin9;
    printState("D9 (PCINT1)", newPin9);
  }
}

// --- Function: Print Pin State to Serial ---
void printState(const char* pinLabel, bool state) {
  Serial.print(pinLabel);
  Serial.print(" changed to: ");
  Serial.println(state ? "HIGH" : "LOW");
}

// --- Function: Update LED Based on Button State ---
void updateLED() {
  if (!pin8State || !pin9State) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}

void loop() {
  if (pinChanged) {
    pinChanged = false;   // Clear flag
    checkPinStateChanges();  // Modular logic
    updateLED();             // Output control
  }
}

