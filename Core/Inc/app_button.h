/*
 * app_button.h
 *
 *  Created on: Mar 19, 2026
 *      Author: 豪
 */

#ifndef INC_APP_BUTTON_H_
#define INC_APP_BUTTON_H_

#include "main.h"

void Button_App_Init(void);
void Button_App_EXTI_Callback(uint16_t GPIO_Pin);
uint8_t Button_App_GetPressed(void);

#endif /* INC_APP_BUTTON_H_ */
