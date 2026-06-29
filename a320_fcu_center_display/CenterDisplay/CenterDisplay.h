#ifndef CENTER_DISPLAY_H
#define CENTER_DISPLAY_H

#include <Arduino.h>
#include <U8g2lib.h>

// Конфигурация пинов
#define CLK_PIN     18  // SCL
#define MOSI_PIN    23  // SDA
#define DC_PIN      17  // DC
#define RESET_PIN   16  // RES
#define CS_PIN      26  // CS

// Кастомные значения
#define COMMAND_PREFIX "FCU_DISPLAY:2:"
#define PING_COMMAND "FCU_DISPLAY:2:PING:PONG"

enum SpeedMode {
    SPD_MODE,
    MACH_MODE
};

enum HdgMode {
    HDG_MODE,
    TRK_MODE
};

enum VerticalMode {
    VS_MODE,
    FPA_MODE
};

// Глобальные переменные режимов
extern SpeedMode currentSpeedMode;
extern HdgMode currentHdgMode;
extern VerticalMode currentVerticalMode;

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
