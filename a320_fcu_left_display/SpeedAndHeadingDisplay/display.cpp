#include "SpeedAndHeadingDisplay.h"

// Данные полета
int currentSpeed = 100;
int currentHeading = 1;
SpdState spdState = SpdState::MANUAL_SPD;
HdgState hdgState = HdgState::MANUAL_HDG;

unsigned long lastUiTimer = 0;

U8G2_SSD1362_256X64_2_4W_SW_SPI display(U8G2_R0, CLK_PIN, MOSI_PIN, CS_PIN, DC_PIN, RESET_PIN);

void initDisplay() {
  display.begin();
}

void updateDisplay() {
  if (debounceDisplayFramebuffer()) {
    display.firstPage();

    do {
      // Статичные надписи сверху окошек
      display.setFont(u8g2_font_6x12_tr);
      display.drawStr(10, 12, "SPD");
      display.drawStr(140, 12, "HDG");
      
      // Переключаемся на крупный шрифт (шрифт _tf поддерживает символ '-')
      display.setFont(u8g2_font_logisoso32_tf);

      // --- ЛЕВОЕ ОКОШКО: СКОРОСТЬ ---
      if (spdState == SpdState::MANAGED_SPD) {
        display.drawStr(10, 56, "---");
        display.drawDisc(80, 46, 4); // Белая точка справа от черточек скорости
      } else {
        char speedBuffer[4]; 
        sprintf(speedBuffer, "%03d", currentSpeed);
        display.drawStr(10, 56, speedBuffer);  
      }

      // --- ПРАВОЕ ОКОШКО: КУРС ---
      if (hdgState == HdgState::MANAGED_HDG) {
        display.drawStr(140, 56, "---");
        display.drawDisc(210, 46, 4); // Белая точка справа от черточек курса (NAV режим)
      } else {
        char headingBuffer[4]; 
        sprintf(headingBuffer, "%03d", currentHeading);
        display.drawStr(140, 56, headingBuffer); 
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
