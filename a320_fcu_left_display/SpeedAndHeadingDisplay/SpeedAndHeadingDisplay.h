#ifndef SPEED_AND_HEADING_DISPLAY_H
#define SPEED_AND_HEADING_DISPLAY_H

#include <Arduino.h>
#include <U8g2lib.h>

// Конфигурация пинов
#define CLK_PIN     18  // SCL
#define MOSI_PIN    23  // SDA
#define DC_PIN      17  // DC
#define RESET_PIN   16  // RES
#define CS_PIN      26  // CS

#define COMMAND_PREFIX "FCU_DISPLAY:1:"
#define PING_COMMAND "FCU_DISPLAY:1:PING:PONG"

enum SpdState {
    MANUAL_SPD,
    MANAGED_SPD
};

enum HdgState {
    MANUAL_HDG,
    MANAGED_HDG
};

extern int currentSpeed;
extern int currentHeading;
extern SpdState spdState;
extern HdgState hdgState;

// Methods for display
void initDisplay();
void updateDisplay();
bool debounceDisplayFramebuffer();

// Methods for serial port
void initSerial();
void doSendHeartbeat();
void processSerialCommands();
void parseCommand(String command);

#endif
