#include "SpeedAndHeadingDisplay.h"

// Данные полета

VNav vnav = {
  .currentSpeed = 100.0,
  .dataMode = VNavMode::SPD,
  .controlMode = ControlMode::MANUAL
};
LNav lnav = {
  .currentHeading = 1,
  .dataMode = LNavMode::HDG,
  .controlMode = ControlMode::MANUAL
};

unsigned long lastUiTimer = 0;

U8G2_SSD1362_256X64_F_4W_HW_SPI display(U8G2_R0, CS_PIN, DC_PIN, RESET_PIN);

void initDisplay() {
  display.begin();
  display.setBusClock(8000000);
}

void updateDisplay() {
  if (!debounceDisplayFramebuffer()) {
    return;
  }

  display.firstPage();

  // Статичные надписи сверху окошек
  display.setFont(u8g2_font_10x20_tr);

  switch (vnav.dataMode) {
    case VNavMode::SPD:
      display.drawStr(10, 20, "SPD");
      break;
    case VNavMode::MACH:
    default:
      display.drawStr(45, 20, "MACH");
      break;
  }

  switch (lnav.dataMode) {
    case LNavMode::HDG:
      display.drawStr(140, 20, "HDG");
      break;
    case LNavMode::TRK:
    default:
      display.drawStr(175, 20, "TRK");
      break;
  }

  // Переключаемся на крупный шрифт (шрифт _tf поддерживает символ '-')
  display.setFont(u8g2_font_logisoso32_tf);

  // --- ЛЕВОЕ ОКОШКО: СКОРОСТЬ ---
  if (vnav.controlMode == ControlMode::MANAGED) {
    display.drawStr(10, 56, "---");
    display.drawDisc(80, 46, 4); // Белая точка справа от черточек скорости
  } else {
    char speedBuffer[4];
    if (vnav.dataMode == VNavMode::MACH) {
      sprintf(speedBuffer, "%.2f", vnav.currentSpeed); 
    } else {
      sprintf(speedBuffer, "%03d", (int)vnav.currentSpeed);
    } 
    display.drawStr(10, 56, speedBuffer);
  }

  // --- ПРАВОЕ ОКОШКО: КУРС ---
  if (lnav.controlMode == ControlMode::MANAGED) {
    display.drawStr(140, 56, "---");
    display.drawDisc(210, 46, 4); // Белая точка справа от черточек курса (NAV режим)
  } else {
    char headingBuffer[4];
    sprintf(headingBuffer, "%03d", lnav.currentHeading);
    display.drawStr(140, 56, headingBuffer);
  }

  display.sendBuffer(); 
}

bool debounceDisplayFramebuffer() {
  if (millis() - lastUiTimer > 33) {
    lastUiTimer = millis();
    return true;
  }
  return false;
}
