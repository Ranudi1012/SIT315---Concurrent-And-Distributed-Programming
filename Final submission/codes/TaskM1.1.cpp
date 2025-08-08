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

// SIT315 – M1QP
// Photodiode as analog light sensor with LED actuator

const int sensorPin = A0;       // Photodiode analog input pin
const int ledPin = 9;           // LED output (PWM pin)

int sensorValue = 0;            // Raw analog value from photodiode
int pwmValue = 0;               // Scaled PWM value (0–255)

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Photodiode Sense-Think-Act system initialized.");
}

void loop() {
  sensorValue = analogRead(sensorPin);      // Read analog light level
  pwmValue = map(sensorValue, 0, 1023, 0, 255);  // Scale to 0–255

  analogWrite(ledPin, pwmValue);            // Adjust LED brightness

  // Output for Serial Monitor & Plotter
  Serial.println(sensorValue);

  delay(500); // Smooth plot & stable reading
}
