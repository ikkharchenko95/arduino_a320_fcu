#include "CenterDisplay.h"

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
  // Убираем префикс устройства
  int index = command.indexOf(COMMAND_PREFIX);
  if (index != -1) {
    command.remove(index, strlen(COMMAND_PREFIX));
  }

  // Парсим режимы
  if (command.startsWith("SPD_MODE:")) {
    String val = command.substring(9);
    if (val == "SPD") currentSpeedMode = SpeedMode::SPD_MODE;
    else if (val == "MACH") currentSpeedMode = SpeedMode::MACH_MODE;
  } 
  else if (command.startsWith("HDG_MODE:")) {
    String val = command.substring(9);
    if (val == "HDG") currentHdgMode = HdgMode::HDG_MODE;
    else if (val == "TRK") currentHdgMode = HdgMode::TRK_MODE;
  } 
  else if (command.startsWith("VS_MODE:")) {
    String val = command.substring(8);
    if (val == "VS") currentVerticalMode = VerticalMode::VS_MODE;
    else if (val == "FPA") currentVerticalMode = VerticalMode::FPA_MODE;
  }
}

void doSendHeartbeat() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}