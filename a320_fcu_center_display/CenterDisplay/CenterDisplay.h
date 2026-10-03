#ifndef CENTER_DISPLAY_H
#define CENTER_DISPLAY_H

#include <Arduino.h>
#include <U8g2lib.h>

// Конфигурация пинов (Аппаратный VSPI на ESP32)
#define CLK_PIN     18  // SCL (Hardware VSPI)
#define MOSI_PIN    23  // SDA (Hardware VSPI)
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
extern bool isDisplayDirty; // Флаг: изменились ли данные

// Methods for display
void initDisplay();
void updateDisplay();

// Methods for serial port
void initSerial();
void doSendHeartbeat();
void processSerialCommands();
void parseCommand(String command);

#endif