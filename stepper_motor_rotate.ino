#include <Stepper.h>

// Define the number of steps per revolution for your motor
// Example: 28BYJ-48 typically uses 2048 or 4096 depending on library
const int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

String inputString = "";  
boolean inputComplete = false;

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(10); 
  Serial.println("Stepper Motor Control Ready!");
  Serial.println("Enter angle in degrees (e.g., 180 or -270):");
}

void loop() {
  if (inputComplete) {
    inputString.trim();

    // Convert input directly to integer degrees
    int degrees = inputString.toInt();

    // Convert degrees to steps
    long steps = mapDegreesToSteps(degrees);

    Serial.print("Rotating ");
    Serial.print(degrees);
    Serial.print(" degrees -> ");
    Serial.print(steps);
    Serial.println(" steps");

    // Rotate motor
    myStepper.step(steps);

    // Reset input
    inputString = "";
    inputComplete = false;
  }
}

// Serial Event: Reads input line from Serial Monitor
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    if (inChar == '\n') {   // user pressed Enter
      inputComplete = true;
    } else {
      inputString += inChar;
    }
  }
}

// Convert degrees to steps
long mapDegreesToSteps(int degrees) {
  return (long)degrees * stepsPerRevolution / 360;
}
