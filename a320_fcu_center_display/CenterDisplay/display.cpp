#include "CenterDisplay.h"

// Определение переменных по умолчанию
SpeedMode currentSpeedMode = SpeedMode::SPD_MODE;
HdgMode currentHdgMode = HdgMode::HDG_MODE;
VerticalMode currentVerticalMode = VerticalMode::VS_MODE;

// Переведен в режим Full Buffer и Hardware SPI
U8G2_SSD1362_256X64_F_4W_HW_SPI display(U8G2_R0, CS_PIN, DC_PIN, RESET_PIN);

void initDisplay() {
  display.begin();
  display.setBusClock(8000000); // Разгон SPI до 8 МГц для мгновенной передачи
}

void updateDisplay() {
  // Экран обновляется МОМЕНТАЛЬНО и ТОЛЬКО тогда, когда пришли новые данные
  if (isDisplayDirty) {
    isDisplayDirty = false; // Сбрасываем флаг

    display.firstPage();
    display.setFont(u8g2_font_helvB18_tr);

    // --- 1. СЕКЦИЯ СКОРОСТИ ---
    if (currentSpeedMode == SpeedMode::SPD_MODE) {
      display.drawStr(15, 42, "SPD");
    } else {
      display.drawStr(15, 42, "MACH");
    }

    // --- 2. СЕКЦИЯ КУРСА ---
    if (currentHdgMode == HdgMode::HDG_MODE) {
      display.drawStr(110, 42, "HDG");
    } else {
      display.drawStr(110, 42, "TRK");
    }

    // --- 3. СЕКЦИЯ ВЕРТИКАЛЬНОЙ СКОРОСТИ ---
    if (currentVerticalMode == VerticalMode::VS_MODE) {
      display.drawStr(200, 42, "V/S");
    } else {
      display.drawStr(200, 42, "FPA");
    }

    display.sendBuffer();
  }
}