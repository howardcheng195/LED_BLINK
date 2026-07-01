/*
 * app_button.c
 *
 *  Created on: Mar 19, 2026
 *      Author: 豪
 */
#include "app_button.h"

static volatile uint8_t button_pressed = 0;

void Button_App_Init(void)
{
    button_pressed = 0;
}

void Button_App_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_0)
    {
        button_pressed = 1;
    }
}

uint8_t Button_App_GetPressed(void)
{
    uint8_t pressed;

    __disable_irq();
    pressed = button_pressed;
    button_pressed = 0;
    __enable_irq();

    return pressed;
}

