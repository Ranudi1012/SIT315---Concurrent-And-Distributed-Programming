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

// === Complete Interrupt-Driven System with PCI and Timer ===

// Task: SIT315 – M1QP 4/4 – PCI + Timer + Multi-Sensor Coordination
// Description:
// - Uses two digital buttons (D8, D9) as PCI inputs
// - Uses a photodiode (A0) as an analog sensor
// - LED1 shows PCI-based logic result
// - LED2 is updated every second (timer interrupt) based on photodiode brightness

// --- Pin Definitions ---
const int buttonPin1 = 8;     // D8 (PCINT0) – Push Button 1
const int buttonPin2 = 9;     // D9 (PCINT1) – Push Button 2
const int led1Pin = 7;        // LED1 for PCI feedback
const int led2Pin = 6;        // LED2 for light-level (PWM)
const int photoPin = A0;      // Photodiode analog input

// --- State Flags ---
volatile bool pciFlag = false;       // Raised by PCI ISR when button state changes
volatile bool timerFlag = false;     // Raised by Timer ISR every 1s
volatile bool pin8State = false;     // Current logic state of D8
volatile bool pin9State = false;     // Current logic state of D9
bool pwmLedState = false;            // State of PWM LED control (optional for toggling)

// --- Setup ---
void setup() {
  // Configure pins
  pinMode(buttonPin1, INPUT_PULLUP);  // Internal pull-up resistors
  pinMode(buttonPin2, INPUT_PULLUP);
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(photoPin, INPUT);

  // Serial monitor init for traceability
  Serial.begin(9600);
  Serial.println("System Initialized");

  // === PCI Configuration ===
  // Enable PCI for PCINT0..7 group (covers D8–D13)
  PCICR |= (1 << PCIE0);      
  PCMSK0 |= (1 << PCINT0);    // Enable PCINT0 for D8 (buttonPin1)
  PCMSK0 |= (1 << PCINT1);    // Enable PCINT1 for D9 (buttonPin2)

  // === Timer1 Configuration ===
  // Setup Timer1 to trigger every 1 second (CTC mode, 1024 prescaler)
  noInterrupts();             // Disable interrupts during setup
  TCCR1A = 0;                 // Clear Timer1 Control Register A
  TCCR1B = 0;                 // Clear Timer1 Control Register B
  TCNT1 = 0;                  // Initialize counter value to 0
  OCR1A = 15624;              // Compare match for 1Hz: (16MHz / (1024*1Hz)) - 1
  TCCR1B |= (1 << WGM12);     // Set CTC mode (Clear Timer on Compare Match)
  TCCR1B |= (1 << CS12) | (1 << CS10);  // Set 1024 prescaler
  TIMSK1 |= (1 << OCIE1A);    // Enable Timer1 compare interrupt
  interrupts();               // Enable global interrupts
}

// --- Main Loop ---
void loop() {
  // Check if PCI interrupt was triggered
  if (pciFlag) {
    pciFlag = false;          // Reset flag before processing
    handlePCIEvent();         // Respond to PCI
  }

  // Check if Timer interrupt occurred
  if (timerFlag) {
    timerFlag = false;        // Reset flag before processing
    handleTimerEvent();       // Respond to Timer event
  }
}

// === ISR Definitions ===

// --- PCI ISR ---
// This ISR fires when D8 or D9 changes state (within PCINT0 group)
ISR(PCINT0_vect) {
  // Read current logic state of the buttons
  bool currentPin8 = digitalRead(buttonPin1) == LOW;
  bool currentPin9 = digitalRead(buttonPin2) == LOW;

  // Only trigger if any state changes
  if (currentPin8 != pin8State || currentPin9 != pin9State) {
    pin8State = currentPin8;
    pin9State = currentPin9;
    pciFlag = true;           // Set flag for main loop to process
  }
}

// --- Timer1 Compare Match ISR ---
// Triggers every 1 second based on Timer1 config
ISR(TIMER1_COMPA_vect) {
  timerFlag = true;           // Set flag for main loop to process
}

// === Handler Functions ===

// --- PCI Handler ---
// Called when PCI detects button change
void handlePCIEvent() {
  // Turn on LED1 if either button is pressed
  digitalWrite(led1Pin, (pin8State || pin9State));

  // Output PCI info to Serial Monitor
  Serial.print("PCI Triggered - D8: ");
  Serial.print(pin8State);
  Serial.print(" D9: ");
  Serial.println(pin9State);
}

// --- Timer Handler ---
// Called every 1 second to update LED2 brightness based on light level
void handleTimerEvent() {
  int lightLevel = analogRead(photoPin);               // Read analog light input
  int brightness = map(lightLevel, 0, 1023, 0, 255);   // Scale to PWM range
  analogWrite(led2Pin, brightness);                    // Update LED2 brightness

  // Log light level and PWM value
  Serial.print("Timer Triggered - Light Level: ");
  Serial.print(lightLevel);
  Serial.print(" | LED Brightness: ");
  Serial.println(brightness);
}