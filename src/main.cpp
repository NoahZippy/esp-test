#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold24pt7b.h>

// 对应原理图 X1 引脚定义 (已核对准确)
#define EPD_CS    15  // X1 Pin 13
#define EPD_DC    0   // X1 Pin 14
#define EPD_RST   2   // X1 Pin 15
#define EPD_BUSY  4   // X1 Pin 16

// 已切换为方案 B：GxEPD2_154_D67 (适配 SSD1681 驱动批次)
GxEPD2_BW<GxEPD2_154_D67, GxEPD2_154_D67::HEIGHT> display(GxEPD2_154_D67(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n[START] 初始化 HINK-E0154A05 (D67)...");

  display.init(115200, true, 2, false);
  display.setRotation(0);
  display.setFont(&FreeMonoBold24pt7b);
  display.setTextColor(GxEPD_BLACK);

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setCursor(40, 115);
    display.print("TEST");
  } while (display.nextPage());

  display.hibernate();
  Serial.println("[DONE] 刷新完成");
}

void loop() {
}
