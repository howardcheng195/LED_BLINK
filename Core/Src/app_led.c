/*
 * app_led.c
 *
 *  Created on: Mar 19, 2026
 *      Author: 豪
 */
#include "app_led.h"
#include "app_button.h"

static uint8_t mode = 0;
static uint8_t led_index = 0;

static uint32_t last_blink_time = 0;
static uint32_t last_button_time = 0;

static uint16_t leds[] = {
    GPIO_PIN_12,
    GPIO_PIN_13,
    GPIO_PIN_14,
    GPIO_PIN_15
};

void LED_App_Init(void)
{
    mode = 0;
    led_index = 0;
    last_blink_time = HAL_GetTick();
    last_button_time = 0;

    HAL_GPIO_WritePin(GPIOD,
                      GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
                      GPIO_PIN_RESET);
}

void LED_App_Update(void)
{
    uint32_t now = HAL_GetTick();

    // 按鍵切模式 + debounce
    if (Button_App_GetPressed())
    {
        if ((now - last_button_time) > 200)
        {
            last_button_time = now;
            mode ^= 1;
            led_index = 0;

            HAL_GPIO_WritePin(GPIOD,
                              GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
                              GPIO_PIN_RESET);

            last_blink_time = now;
        }
    }

    // mode 0: PD12 每 5 秒切換
    if (mode == 0)
    {
        if ((now - last_blink_time) > 5000)
        {
            HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
            last_blink_time = now;
        }
    }
    // mode 1: PD12 -> PD13 -> PD14 -> PD15 依序亮
    else
    {
        if ((now - last_blink_time) > 500)
        {
            HAL_GPIO_WritePin(GPIOD,
                              GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
                              GPIO_PIN_RESET);

            HAL_GPIO_WritePin(GPIOD, leds[led_index], GPIO_PIN_SET);

            led_index = (led_index + 1) % 4;
            last_blink_time = now;
        }
    }
}
