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

// === SIT315 – M1QP ===
// Analog Photodiode + Push Button (Interrupt)
// LED turns ON only when both light detected AND button pressed
// Enhanced Version – Includes state change detection for optimized serial output

// --- Pin Definitions ---
const int sensorPin = A0;        // Photodiode connected to analog input A0
const int ledPin = 9;            // LED connected to PWM-capable pin D9
const int buttonPin = 2;         // Push button on D2 (interrupt pin)

// --- State Tracking ---
volatile bool buttonPressed = false; // Flag set by ISR
int lightLevel = 0;                 // Raw analog value from photodiode (0–1023)
int pwmValue = 0;                   // LED brightness (0–255)

// --- New Variables for Change Detection ---
bool lastButtonState = false;       // Tracks previous button state for transition detection
int lastPwmValue = -1;              // Tracks previous LED brightness to avoid repeated serial output

// --- ISR: Interrupt Service Routine ---
void buttonISR() {
  buttonPressed = true;  // Set flag when button is pressed
}

void setup() {
  // Pin Modes
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Using internal pull-up resistor

  // Start Serial
  Serial.begin(9600);
  Serial.println("System Initialized: LED will fade based on light, if button is pressed.");

  // Attach interrupt on falling edge (button press = LOW)
  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);
}

// --- Sensor Reading and LED Control with Change Detection ---
void handleSensorLogic() {
  // Read light level from photodiode
  lightLevel = analogRead(sensorPin);

  // Map and constrain light level to PWM range
  pwmValue = map(lightLevel, 0, 1023, 0, 255);
  pwmValue = constrain(pwmValue, 0, 255);

  // Check if button was pressed
  if (buttonPressed) {
    analogWrite(ledPin, pwmValue);  // Set LED brightness

    // Only print to Serial if LED brightness or button state changed
    if (pwmValue != lastPwmValue || !lastButtonState) {
      printSerialStatus(true);         // --- Serial Feedback ---
      lastPwmValue = pwmValue;         // Update last brightness
      lastButtonState = true;          // Update button state
    }
  } else {
    digitalWrite(ledPin, LOW);         // Turn off LED

    // Only print to Serial if button just released
    if (lastButtonState) {
      printSerialStatus(false);        // --- Serial Feedback ---
      lastButtonState = false;         // Update button state
    }
  }
}

// --- Serial Feedback Function (Prints Status Change Only) ---
void printSerialStatus(bool isButtonOn) {
  Serial.print("Light Level: ");
  Serial.print(lightLevel);
  Serial.print(" | Button: ");
  Serial.print(isButtonOn ? "ON" : "OFF");

  if (isButtonOn) {
    Serial.print(" | LED Brightness: ");
    Serial.print(pwmValue);
    Serial.println(" --> LED FADING");
  } else {
    Serial.println(" | LED OFF");
  }
}

void loop() {
  handleSensorLogic();  // Modular handling of sensor + button logic
  delay(500);           // For stability and readable serial output
}




