#ifndef VERTICAL_SPEED_AND_ALT_DISPLAY_H
#define VERTICAL_SPEED_AND_ALT_DISPLAY_H

#include <Arduino.h>
#include <U8g2lib.h>

#define CLK_PIN     18  
#define MOSI_PIN    23  
#define DC_PIN      17  
#define RESET_PIN   16  
#define CS_PIN      26  

#define COMMAND_PREFIX "FCU_DISPLAY:3:"
#define PING_COMMAND "FCU_DISPLAY:3:PING:PONG"

enum FcuMode {
    HDG_VS,
    TRK_FPA
};

enum VsState {
    MANUAL_VS,
    MANAGED
};

// Глобальные переменные данных полета
extern int currentAltitude;
extern int altRange;
extern FcuMode fcuMode;
extern VsState vsState;
extern int verticalSpeedValue; // Хранит сырое значение из порта (-2500 или +15)

void initDisplay();
void updateDisplay();
bool debounceDisplayFramebuffer();

void initSerial();
void doSendHeartbeat();
void processSerialCommands();
void parseCommand(String command);

#endif