#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "board.h"
#include <stdint.h>

/* Snapshot for Keil Watch. Access only under the controller mutex. */
typedef struct {
    LightState state;
    uint8_t pedestrian_request;
    uint32_t state_started_tick;
    uint32_t version;
    uint32_t displayed_version;
} ControllerData;

void Controller_Start(void);
void Controller_ButtonISR(void);
#endif
