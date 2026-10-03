#include "CenterDisplay.h"

String serialInputString = "";
unsigned long previousHeartbeatSentAt = 0; 
const long heartbeatInterval = 1000;

bool isDisplayDirty = true; // true при старте, чтобы отрисовать начальный экран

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

  // Парсим режимы и взводим флаг обновления ТОЛЬКО при реальном изменении данных
  if (command.startsWith("SPD_MODE:")) {
    String val = command.substring(9);
    SpeedMode newMode = (val == "SPD") ? SpeedMode::SPD_MODE : SpeedMode::MACH_MODE;
    if (currentSpeedMode != newMode) {
      currentSpeedMode = newMode;
      isDisplayDirty = true; 
    }
  } 
  else if (command.startsWith("HDG_MODE:")) {
    String val = command.substring(9);
    HdgMode newMode = (val == "HDG") ? HdgMode::HDG_MODE : HdgMode::TRK_MODE;
    if (currentHdgMode != newMode) {
      currentHdgMode = newMode;
      isDisplayDirty = true;
    }
  } 
  else if (command.startsWith("VS_MODE:")) {
    String val = command.substring(8);
    VerticalMode newMode = (val == "VS") ? VerticalMode::VS_MODE : VerticalMode::FPA_MODE;
    if (currentVerticalMode != newMode) {
      currentVerticalMode = newMode;
      isDisplayDirty = true;
    }
  }
}

void doSendHeartbeat() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}