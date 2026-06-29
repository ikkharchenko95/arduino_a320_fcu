#include "CenterDisplay.h"

// Определение переменных по умолчанию
SpeedMode currentSpeedMode = SpeedMode::SPD_MODE;
HdgMode currentHdgMode = HdgMode::HDG_MODE;
VerticalMode currentVerticalMode = VerticalMode::VS_MODE;

unsigned long lastUiTimer = 0;

U8G2_SSD1362_256X64_2_4W_SW_SPI display(U8G2_R0, CLK_PIN, MOSI_PIN, CS_PIN, DC_PIN, RESET_PIN);

void initDisplay() {
  display.begin();
}

void updateDisplay() {
  if (debounceDisplayFramebuffer()) {
    display.firstPage();
    do {
      // Ставим жирный красивый шрифт среднего размера
      display.setFont(u8g2_font_helvB18_tr);

      // --- 1. СЕКЦИЯ СКОРОСТИ (Левая треть, x = 15) ---
      if (currentSpeedMode == SpeedMode::SPD_MODE) {
        display.drawStr(15, 42, "SPD");
      } else {
        display.drawStr(15, 42, "MACH");
      }

      // --- 2. СЕКЦИЯ КУРСА (Центральная треть, x = 110) ---
      if (currentHdgMode == HdgMode::HDG_MODE) {
        display.drawStr(110, 42, "HDG");
      } else {
        display.drawStr(110, 42, "TRK");
      }

      // --- 3. СЕКЦИЯ ВЕРТИКАЛЬНОЙ СКОРОСТИ (Правая треть, x = 200) ---
      if (currentVerticalMode == VerticalMode::VS_MODE) {
        display.drawStr(200, 42, "V/S");
      } else {
        display.drawStr(200, 42, "FPA");
      }

    } while (display.nextPage());
  }
}

bool debounceDisplayFramebuffer() {
  if (millis() - lastUiTimer > 33) {
    lastUiTimer = millis();
    return true;
  }
  return false;
}