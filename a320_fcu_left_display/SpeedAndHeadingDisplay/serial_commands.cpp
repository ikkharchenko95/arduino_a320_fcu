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
    vnav.dataMode = VNavMode::SPD;
    vnav.currentSpeed = command.substring(4).toFloat();
  } 
  else if (command.startsWith("MACH:")) {
    vnav.dataMode = VNavMode::MACH;
    vnav.currentSpeed = command.substring(5).toFloat();
  } 
  else if (command.startsWith("VNAV_DATA_MODE:")) {
    String stateStr = command.substring(15);
    if (stateStr == "SPD") { vnav.dataMode = VNavMode::SPD; }
    else if (stateStr == "MACH") { vnav.dataMode = VNavMode::MACH; }
  }
  else if (command.startsWith("VNAV_CONTROL_MODE:")) {
    String stateStr = command.substring(18);
    if (stateStr == "MANAGED") { vnav.controlMode = ControlMode::MANAGED; }
    else if (stateStr == "MANUAL") { vnav.controlMode = ControlMode::MANUAL; }
  }
  else if (command.startsWith("HDG:")) {
    lnav.dataMode = LNavMode::HDG;
    lnav.currentHeading = command.substring(4).toInt();
  }
  else if (command.startsWith("TRK:")) {
    lnav.dataMode = LNavMode::TRK;
    lnav.currentHeading = command.substring(4).toInt();
  }
  else if (command.startsWith("LNAV_DATA_MODE:")) {
    String stateStr = command.substring(15);
    if (stateStr == "HDG") { lnav.dataMode = LNavMode::HDG; }
    else if (stateStr == "TRK") { lnav.dataMode = LNavMode::TRK; }
  }
  else if (command.startsWith("LNAV_CONTROL_MODE:")) {
    String stateStr = command.substring(18);
    if (stateStr == "MANAGED") { lnav.controlMode = ControlMode::MANAGED; }
    else if (stateStr == "MANUAL") { lnav.controlMode = ControlMode::MANUAL; }
  }
}

void doSendHeartbeat() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}
