/*
 * controller.h
 * Shared traffic data layout and functions called from startup and the button interrupt.
 * Educational STM32F407 Discovery / RTX5 project.
 */

#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "board.h"
#include <stdint.h>

/* Snapshot for Keil Watch. Access only under the controller mutex. */
/* Shared notebook used by both tasks; guard access with state_mutex. */
typedef struct {
    LightState state;              /* Which light pattern is selected? */
    uint8_t pedestrian_request;    /* 1 means someone asked to cross. */
    uint32_t state_started_tick;   /* RTOS clock when this state began. */
    uint32_t version;              /* Increases each time the state changes. */
    uint32_t displayed_version;    /* Last version shown on the LEDs. */
} ControllerData;

/* Create all the RTOS workers and synchronization objects. */
void Controller_Start(void);
/* Quick interrupt-safe signal: a pedestrian pressed the button. */
void Controller_ButtonISR(void);
#endif
