//// Foot pedal for welding table - version 0.1
/*
Operation:
  - Read analog input
  - If value has changed beyond hysterese: Send immediately
  - Or wait until it is time to send to not overflow the serial port
  - send the value to the HC-12 
*/

// Pins
int potmeterPin = A0;

int oldPotValue = 0;
int potHys = 18; // Hysterese for determining if a change is big enough to trigger a send


unsigned long sendTime = 0;
unsigned long sendDelay = 100;

// Flag to indicate a change and thereby an immediate send is needed
bool sendNow = false;

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);

  // Set up the power pins for the Potentiometer
  pinMode(potmeterPin, INPUT);  

}


void loop() {
  readAnalogValue(); // read, smooth and store

  serialSendTimed(); // At intervals (100ms?) compose serial message and send it
}


float readAnalogValue(){
  // 1. Read the raw 10-bit value (0 to 1023)
  int readPotValue = analogRead(potmeterPin);

  // The analog input has a lot of noise, so we need a bit of hysteresis before we accept a change.
  if(readPotValue < oldPotValue - potHys || readPotValue > oldPotValue + potHys){
    
    oldPotValue = readPotValue;
    sendNow = true; // Instruct serialSend to send immediately
  }

}

void serialSendTimed(){
  // Send if it is time to send (millis has grown over timeToSend)
  if(millis() - sendTime > sendDelay || sendNow == true){
    // ??? VI skal have deadzone fra 0-10 og bruge hele range fra 10-1023 oversat til 0-100
    float val = (float)((oldPotValue / 1023.0) * 100.0); // Change the value from 0-1023 to 0-100

    // ?? Maybe at some point make a "clamp to 0" below a certain value?
    if(val < 2.0) val = 0;

    // Serial1 is connected to the HC-10
    // We should make a checksum at some point???
    Serial1.print("I1234,P");
    Serial1.println(val,0); // 1 decimal place

    // Send the same to the serial port usb for debugging
    Serial.print("I1234,P");
    Serial.println(val,0); // 1 decimal place

    sendTime = millis();
    sendNow = false;
  }

}