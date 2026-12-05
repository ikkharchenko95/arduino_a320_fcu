#include "VerticalSpeedAndAltDisplay.h"

void setup() {
  initSerial();
  initDisplay();
}

void loop() {
  processSerialCommands();
  updateDisplay();
  
  doSendHeartbeat();
}
