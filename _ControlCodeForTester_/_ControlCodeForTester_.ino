#include <P1AM.h>
#include <Arduino.h>


// Pin defs
const uint8_t inputSlot1 = 1;
const uint8_t inputPin1 = 6; //input pin for foot pedal
const uint8_t inputSlot2 = 1;
const uint8_t inputPin2 = 2; //input pin for metal contact switch
const uint8_t inputSlot3 = 1;
const uint8_t inputPin3 = 3;  // input pin for timer duration knob - 3 seconds(off position) or 10 seconds(on position)
const uint8_t outputSlot1 = 2;
const uint8_t outputPin1 = 7; //output pin for solenoid valve
const uint8_t outputSlot2 = 2;
const uint8_t outputPin2 = 1; //output for indicator light 1
const uint8_t outputSlot3 = 2;
const uint8_t outputPin3 = 3; //output for indicator light 2


// Timer/state vars.
bool output1Active = false; // have all I/Os listed as false first.
bool output2Active = false;
bool output3Active = false;
bool input1State = false;
bool input2State = false;
bool input3State = false;
unsigned long timerStartTime = 0;
unsigned long timerDuration = 10000; // Default to 10 seconds


void setup() {
  Serial.begin(9600); //set baud rate
  P1.init(); // Initialization of the PLC
  Serial.println("PLC initialized.");


  // Set output pins as output
  P1.writeDiscrete(LOW, outputSlot1, outputPin1); // output 1 starts LOW
  P1.writeDiscrete(LOW, outputSlot2, outputPin2); // output 2 starts LOW
  P1.writeDiscrete(LOW, outputSlot3, outputPin3); // and output 3 starts LOW
  Serial.println("Output pins configured.");
}


void loop() {
  // Read input pin 1 state
  input1State = P1.readDiscrete(inputSlot1, inputPin1);


  // Check if input 1 is activated to activate output 1 and output 3
  if (input1State && !output1Active) {
    // Activate output 1
    P1.writeDiscrete(HIGH, outputSlot1, outputPin1);
    Serial.println("Output 1 activated.");
   
    // Activate output 3
    P1.writeDiscrete(HIGH, outputSlot3, outputPin3);
    Serial.println("Output 3 activated.");


    // Set output1Active and output3Active
    output1Active = true;
    output3Active = true;


    // Reset timer
    timerStartTime = 0;
  }


  // Read input pin 2 state
  input2State = P1.readDiscrete(inputSlot2, inputPin2);


  // Read input pin 3 state
  input3State = P1.readDiscrete(inputSlot3, inputPin3);


  // Set timer duration based on input 3 state
  if (input3State) {
    timerDuration = 10000; // 10 seconds if input 3 is HIGH
  } else {
    timerDuration = 3000;  // 3 seconds if input 3 is LOW
  }


  // Check if input 2 is activated to start the timer
  if (input2State && output1Active && timerStartTime == 0) {
    // Record the timer start time
    timerStartTime = millis();
    Serial.println("Timer started for Output 1, Output 2, and Output 3 deactivation.");


    // Activate output 2 when the timer starts
    P1.writeDiscrete(HIGH, outputSlot2, outputPin2);
    Serial.println("Output 2 activated.");
    output2Active = true;
  }


  // Check if the timer duration has elapsed
  if (timerStartTime != 0 && millis() - timerStartTime >= timerDuration) {
    // Deactivate output 1
    P1.writeDiscrete(LOW, outputSlot1, outputPin1);
    Serial.println("Output 1 deactivated after timer.");
    output1Active = false; // Reset output1


    // Deactivate output 2
    P1.writeDiscrete(LOW, outputSlot2, outputPin2);
    Serial.println("Output 2 deactivated after timer.");
    output2Active = false; // Reset output2Active


    // Deactivate output 3
    P1.writeDiscrete(LOW, outputSlot3, outputPin3);
    Serial.println("Output 3 deactivated after timer.");
    output3Active = false; // Reset output3


    timerStartTime = 0; // Reset timer
  }


  // Delay for loop timing
  delay(100);




