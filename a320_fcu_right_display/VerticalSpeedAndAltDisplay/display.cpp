#include "VerticalSpeedAndAltDisplay.h"

// Определение переменных
int currentAltitude = 1000;
int altRange = 100;
FcuMode fcuMode = FcuMode::HDG_VS;
VsState vsState = VsState::MANAGED; // По умолчанию пусть будут черточки
int verticalSpeedValue = 0;

unsigned long lastUiTimer = 0;

U8G2_SSD1362_256X64_2_4W_SW_SPI display(U8G2_R0, CLK_PIN, MOSI_PIN, CS_PIN, DC_PIN, RESET_PIN);

void initDisplay() {
  display.begin();
}

void updateDisplay() {
  if (debounceDisplayFramebuffer()) {
    display.firstPage();
    do {
        // --- ЛЕВАЯ ЧАСТЬ: ВЫСОТА ---
        display.setFont(u8g2_font_6x10_tf);
        display.drawStr(10, 12, "ALT");
        
        // Индикатор шага высоты (100 / 1000) под надписью ALT
        if (altRange == 1000) {
            display.drawStr(40, 12, "1000");
        } else {
            display.drawStr(40, 12, "100");
        }

        display.setFont(u8g2_font_logisoso32_tn); // Хороший крупный шрифт для высоты
        display.setCursor(10, 52);
        display.print(currentAltitude);


        // --- ПРАВАЯ ЧАСТЬ: ВЕРТИКАЛЬНОЕ УПРАВЛЕНИЕ (X смещение = 140) ---
        
        // 1. Отрисовка верхних текстовых меток режима
        display.setFont(u8g2_font_6x10_tf);
        if (fcuMode == FcuMode::HDG_VS) {
            display.drawStr(140, 12, "V/S");
            display.drawStr(185, 12, "LVL/CH");
        } else {
            display.drawStr(140, 12, "FPA");
        }

        // 2. Отрисовка основного значения (Цифры или Черточки)
        if (vsState == VsState::MANAGED) {
            // Режим MANAGED: Рисуем черточки и точку
            display.setFont(u8g2_font_logisoso32_tf); // Текстовый шрифт для черточек
            display.drawStr(140, 52, "---");
            
            // Рисуем маленькую заполненную точку справа от черточек
            display.drawDisc(210, 42, 4); 
        } 
        else {
            // Режим MANUAL_VS: Выводим реальные цифры
            display.setFont(u8g2_font_logisoso32_tf);
            display.setCursor(140, 52);

            if (fcuMode == FcuMode::HDG_VS) {
                // 1. Включаем маску подписей V/S и LVL/CH
                // 2. Интерпретируем VERTICAL_SPEED как футы в минуту:
                int displayedVs = verticalSpeedValue / 100;
                if (displayedVs == 0) {
                    display.print("00"); // Ноль на FCU Airbus отображается как два нуля
                } else {
                    if (verticalSpeedValue > 0) display.print("+");
                    display.print(displayedVs);
                }
            } 
            else if (fcuMode == FcuMode::TRK_FPA) {
                // 1. Гасим LVL/CH, включаем маску подписи FPA
                // 2. Интерпретируем VERTICAL_SPEED как угол (градусы):
                float fpaAngle = verticalSpeedValue / 10.0;
                if (fpaAngle > 0) display.print("+");
                display.print(fpaAngle, 1); // Формат X.X (один знак после запятой)
            }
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
