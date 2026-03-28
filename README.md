# 🔧 STM32 LED Control with Button 

使用 **STM32F407G-DISC1** 實作的按鍵控制 LED 專案，透過 **EXTI 中斷 + 非阻塞式時間控制**，並採用 **模組化架構（Button / LED 分離）**，模擬實務韌體設計流程。

---

## 🎯 Demo 功能

- 🔘 按鍵（PA0）切換模式
- 💡 LED 顯示兩種模式：

| Mode | 行為 |
|------|------|
| Mode 0 | PD12 每 5 秒閃爍 |
| Mode 1 | PD12 → PD13 → PD14 → PD15 流水燈（500 ms） |

---

## 🧠 設計亮點（面試重點）

- **Interrupt-driven design**
  - EXTI 中斷只負責「通知事件」
  - 主迴圈處理邏輯（避免 ISR 過重）

- **Debounce 機制**
  - 使用時間差過濾按鍵彈跳（200 ms）

- **Non-blocking timing**
  - 使用 `HAL_GetTick()` 控制時間
  - 避免 `HAL_Delay()` 阻塞系統

- **Modular architecture**
  - `app_button`：事件輸入
  - `app_led`：系統行為
  - `main`：流程控制

---

## 🏗️ 專案架構

```bash
Core/
├── Src/
│   ├── main.c
│   ├── app_button.c
│   └── app_led.c
├── Inc/
│   ├── app_button.h
│   └── app_led.h
```

---

## ⚙️ 核心技術
- STM32 HAL Driver
- GPIO / EXTI Interrupt
- Software Debounce
- Non-blocking State Control
- Embedded Modular Design (C)
