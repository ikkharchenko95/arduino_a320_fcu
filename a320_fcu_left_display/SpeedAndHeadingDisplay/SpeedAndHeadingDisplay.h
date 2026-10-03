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

enum ControlMode {
    MANUAL,
    MANAGED    
};

enum VNavMode {
    SPD,
    MACH
};

struct VNav {
    float currentSpeed;
    VNavMode dataMode;
    ControlMode controlMode;
};

enum LNavMode {
    HDG,
    TRK
};

struct LNav {
    int currentHeading;
    LNavMode dataMode;
    ControlMode controlMode;
};

extern VNav vnav;
extern LNav lnav;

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
