#include "SpeedAndHeadingDisplay.h"

String serialInputString = "";
unsigned long previousHeartbeatSentAt = 0; 
const long heartbeatInterval = 1000;

void initSerial() {
  Serial.begin(115200);
}

void processSerialCommands() {
  while (Serial.available() > 0) {
    char inChar = (char)Serial.read();
    
    if (inChar == '\n' || inChar == '\r') {
      if (serialInputString.length() > 0) {
        serialInputString.trim();
        parseCommand(serialInputString);
        serialInputString = "";
      }
    } else {
      serialInputString += inChar;
    }
  }
}

void parseCommand(String command) {
  int index = command.indexOf(COMMAND_PREFIX);
  if (index != -1) {
    command.remove(index, strlen(COMMAND_PREFIX));
  }

  if (command.startsWith("SPD:")) {
    currentSpeed = command.substring(4).toInt();
  } 
  else if (command.startsWith("HDG:")) {
    currentHeading = command.substring(4).toInt();
  }
  else if (command.startsWith("SPD_MANAGED:")) {
    String stateStr = command.substring(12);
    if (stateStr == "MANAGED") spdState = SpdState::MANAGED_SPD;
    else if (stateStr == "MANUAL_SPD") spdState = SpdState::MANUAL_SPD;
  }
  else if (command.startsWith("HDG_MANAGED:")) {
    String stateStr = command.substring(12);
    if (stateStr == "MANAGED") hdgState = HdgState::MANAGED_HDG;
    else if (stateStr == "MANUAL_HDG") hdgState = HdgState::MANUAL_HDG;
  }
}

void doSendHeartbeat() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}
