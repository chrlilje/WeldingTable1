void setPedalPosition(long value){
  // ??? Implement some rails for the position of the pedal
  pedalPosition = value;
  if(pedalPosition <= 4) pedalPosition = 0;  // Clear 0 point

  long newStepperSpeed = (pedalPosition * stepperMaxSpeed + 50) / 100;
  setStepperSpeed(newStepperSpeed);
}
void setPedalButtonState(long value){
  // ??? Implement rails

  pedalButton = value;
}