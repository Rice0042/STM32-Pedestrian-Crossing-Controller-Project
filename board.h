/*
 * board.h
 * Public hardware interface: light names and functions other files may call.
 * Educational STM32F407 Discovery / RTX5 project.
 */

#ifndef BOARD_H
#define BOARD_H
#include "stm32f4xx_hal.h"

/* The four situations the traffic controller can be in. */
typedef enum {
    LIGHT_GREEN = 0,
    LIGHT_YELLOW,
    LIGHT_WALK,
    LIGHT_CLEAR
} LightState;

/* Configure clocks, LEDs, and the blue pedestrian button. */
void Board_Init(void);
/* Convert a traffic state into physical LED ON/OFF signals. */
void Board_Display(LightState state);
/* Stop the program in a visible error state (red LED). */
void Error_Handler(void);
#endif
