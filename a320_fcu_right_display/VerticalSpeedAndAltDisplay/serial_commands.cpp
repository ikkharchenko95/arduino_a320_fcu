#include "VerticalSpeedAndAltDisplay.h"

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
  // Убираем префикс "FCU_DISPLAY:3:" если он есть
  int index = command.indexOf(COMMAND_PREFIX);
  if (index != -1) {
    command.remove(index, strlen(COMMAND_PREFIX));
  }

  if (command.startsWith("ALT:")) {
    currentAltitude = command.substring(4).toInt();
  } 
  else if (command.startsWith("ALT_RANGE:")) {
    altRange = command.substring(10).toInt();
  } 
  else if (command.startsWith("FCU_MODE:")) {
    String modeStr = command.substring(9);
    if (modeStr == "HDG_VS") fcuMode = FcuMode::HDG_VS;
    else if (modeStr == "TRK_FPA") fcuMode = FcuMode::TRK_FPA;
  } 
  else if (command.startsWith("VS_MANAGED:")) {
    String stateStr = command.substring(11);
    if (stateStr == "MANAGED") vsState = VsState::MANAGED;
    else if (stateStr == "MANUAL_VS") vsState = VsState::MANUAL_VS;
  } 
  else if (command.startsWith("VERTICAL_SPEED:")) {
    verticalSpeedValue = command.substring(15).toInt();
  }
}

void doSendHeartbeat() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}