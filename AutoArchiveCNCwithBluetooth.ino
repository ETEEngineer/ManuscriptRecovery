// Include required libraries
#include <AFMotor.h>
#include <SoftwareSerial.h>

// Define the 3 motors connected to the shield
AF_DCMotor leftTrack(1);  // Motor plugged into M1
AF_DCMotor rightTrack(2); // Motor plugged into M2
AF_DCMotor mechMotor(3);  // Mechanism/Arm plugged into M3

// Set up Bluetooth 
SoftwareSerial btSerial(A0, A1); 

// --- MANUAL SPEED SETTINGS ---
int leftTrackSpeed = 88; 
int rightTrackSpeed = 100; 
int mechSpeed = 150;  

// --- HORIZONTAL TRAVEL CALIBRATION ---
// Milliseconds required to travel from full Right to full Left.
int travelTime = 1200; 

// Software Locks to prevent motor burnout
// Assuming the mechanism starts at the RIGHTmost position on power-up
bool isMechLeft = false;
bool isMechRight = true; 

void setup() {
  Serial.begin(9600);      
  btSerial.begin(9600);    
  
  Serial.println("System Ready.");
  btSerial.println("Horizontal DC Mechanism Mode: Software Locks Active.");

  leftTrack.setSpeed(leftTrackSpeed);
  rightTrack.setSpeed(rightTrackSpeed);
  mechMotor.setSpeed(mechSpeed);

  leftTrack.run(RELEASE);
  rightTrack.run(RELEASE);
  mechMotor.run(RELEASE);
}

void loop() {
  if (btSerial.available()) {
    char command = btSerial.read(); 
    
    switch (command) {
      // --- TRACK CONTROLS ---
      case 'F': leftTrack.run(FORWARD); rightTrack.run(FORWARD); break;
      case 'B': leftTrack.run(BACKWARD); rightTrack.run(BACKWARD); break;
      case 'L': leftTrack.run(BACKWARD); rightTrack.run(FORWARD); break; // Track turn left
      case 'R': leftTrack.run(FORWARD); rightTrack.run(BACKWARD); break; // Track turn right
      case 'S': leftTrack.run(RELEASE); rightTrack.run(RELEASE); break;

      // --- HORIZONTAL MECHANISM CONTROLS ---
      case 'Q': // Move Mechanism LEFT
        if (!isMechLeft) {
          btSerial.println("Moving Mechanism Left...");
          mechMotor.run(FORWARD); // Change to BACKWARD if motor spins opposite
          delay(travelTime);     
          mechMotor.run(RELEASE); 
          
          isMechLeft = true;
          isMechRight = false;
          btSerial.println("Reached Left End-Point.");
        } else {
          btSerial.println("WARNING: Mechanism is already fully Left.");
        }
        break;
        
      case 'E': // Move Mechanism RIGHT
        if (!isMechRight) {
          btSerial.println("Moving Mechanism Right...");
          mechMotor.run(BACKWARD); // Change to FORWARD if motor spins opposite
          delay(travelTime);     
          mechMotor.run(RELEASE); 
          
          isMechRight = true;
          isMechLeft = false;
          btSerial.println("Reached Right End-Point.");
        } else {
          btSerial.println("WARNING: Mechanism is already fully Right.");
        }
        break;
        
      case 'X': // Emergency Stop
        mechMotor.run(RELEASE); 
        break;
    }
  }
}