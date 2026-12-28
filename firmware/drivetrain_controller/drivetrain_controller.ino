#include <Arduino.h>

// ---------------- Motor Pins ----------------
#define pwm1 8
#define dir1 23

#define pwm2 9
#define dir2 25

#define pwm3 10
#define dir3 27

#define pwm4 11
#define dir4 29

#define pwm5 12
#define dir5 31

#define pwm6 13
#define dir6 33

// ---------------- RPM Limits ----------------
#define MIN_RPM -50
#define MAX_RPM  50

// ---------------- Variables ----------------
int SetpointLeft = 0;
int SetpointRight = 0;
String inputBuffer = ""; // Added buffer for non-blocking serial

// ---------------- Functions ----------------
void setMotor(int pwmPin, int dirPin, int rpm) {
  int speed = map(abs(rpm), 0, MAX_RPM, 0, 255); // Scale RPM → PWM

  // ---- REVERSED LOGIC ----
  if (rpm > 0) {
    digitalWrite(dirPin, LOW);    // Forward
  } else if (rpm < 0) {
    digitalWrite(dirPin, HIGH);   // Backward
  } else {
    speed = 0; // Stop
  }

  analogWrite(pwmPin, speed);
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);

  pinMode(pwm1, OUTPUT); pinMode(dir1, OUTPUT);
  pinMode(pwm2, OUTPUT); pinMode(dir2, OUTPUT);
  pinMode(pwm3, OUTPUT); pinMode(dir3, OUTPUT);
  pinMode(pwm4, OUTPUT); pinMode(dir4, OUTPUT);
  pinMode(pwm5, OUTPUT); pinMode(dir5, OUTPUT);
  pinMode(pwm6, OUTPUT); pinMode(dir6, OUTPUT);

  Serial.println("SYSTEM_READY"); // Confirmation for 'cat' test
  Serial.println("Enter motor command: lXX,rYY (XX,YY -50 to 50)");
}

// ---------------- Loop ----------------
void loop() {
  // Non-blocking serial read to prevent I/O hanging
  while (Serial.available() > 0) {
    char c = Serial.read();
    
    if (c == '\n') { // Check for newline terminator
      inputBuffer.trim();

      if (inputBuffer.startsWith("l") && inputBuffer.indexOf(",r") > 0) {
        int commaPos = inputBuffer.indexOf(",r");
        SetpointLeft  = inputBuffer.substring(1, commaPos).toInt();
        SetpointRight = inputBuffer.substring(commaPos + 2).toInt();

        // Apply to motors
        setMotor(pwm1, dir1, SetpointLeft);
        setMotor(pwm3, dir3, SetpointLeft);
        setMotor(pwm5, dir5, SetpointLeft);

        setMotor(pwm2, dir2, SetpointRight);
        setMotor(pwm4, dir4, SetpointRight);
        setMotor(pwm6, dir6, SetpointRight);

        // Feedback to terminal
        Serial.print("ACK | Left: "); Serial.print(SetpointLeft);
        Serial.print(" | Right: "); Serial.println(SetpointRight);
      } 
      else if (inputBuffer.length() > 0) {
        Serial.println("Invalid format! Use lXX,rYY");
      }
      
      inputBuffer = ""; // Reset buffer after processing
    } 
    else {
      inputBuffer += c; // Build string character by character
    }
  }
}
