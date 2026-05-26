#include <Arduino.h>

/**
 * 接线说明 (PZ254R-11-06P 连接器):
 *   Pin 1 -> VCC
 *   Pin 2 -> GND
 *   Pin 3 -> GPIO 0  (io4 按键 + LED)
 *   Pin 4 -> GPIO 1  (io3 按键 + LED)
 *   Pin 5 -> GPIO 2  (io2 按键 + LED)
 *   Pin 6 -> GPIO 3  (io1 按键 + LED)
 *
 * 电路假设:
 *   按键: VCC --> 按键 --> GPIO (外部下拉至 GND), 按下读 HIGH
 *   LED : GPIO --> 限流电阻 --> LED --> GND,     输出 HIGH 点亮
 *
 * 由于按键与 LED 共用同一 GPIO, 采用分时复用:
 *   读取阶段 (~20 µs): 切换为输入, 采样按键状态
 *   驱动阶段 (~5 ms) : 切换为输出, 驱动 LED
 *   LED 占空比 ≈ 99.6%, 无可见闪烁
 */

// io1->GPIO3, io2->GPIO2, io3->GPIO1, io4->GPIO0
static const uint8_t PINS[4] = {3, 2, 1, 0};
static bool ledOn[4]         = {false, false, false, false};

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(PINS[i], INPUT_PULLDOWN);
  }
}

void loop() {
  // ── 读取阶段: 将所有引脚切换为输入, 采样按键 ──
  for (int i = 0; i < 4; i++) {
    pinMode(PINS[i], INPUT_PULLDOWN);
  }
  delayMicroseconds(20); // 等待引脚电平稳定

  for (int i = 0; i < 4; i++) {
    ledOn[i] = (digitalRead(PINS[i]) == HIGH); // 按下 -> HIGH
  }

  // ── 驱动阶段: 将所有引脚切换为输出, 驱动 LED ──
  for (int i = 0; i < 4; i++) {
    pinMode(PINS[i], OUTPUT);
    digitalWrite(PINS[i], ledOn[i] ? HIGH : LOW);
  }

  delay(5); // 5 ms 驱动时间后再次扫描
}