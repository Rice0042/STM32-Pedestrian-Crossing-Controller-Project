#ifndef BOARD_H
#define BOARD_H
#include "stm32f4xx_hal.h"

typedef enum {
    LIGHT_GREEN = 0,
    LIGHT_YELLOW,
    LIGHT_WALK,
    LIGHT_CLEAR
} LightState;

void Board_Init(void);
void Board_Display(LightState state);
void Error_Handler(void);
#endif
