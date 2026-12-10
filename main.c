/*
 * main.c
 * Application entry point: initialize the board, create RTOS objects, then start scheduling.
 * Educational STM32F407 Discovery / RTX5 project.
 */

#include "board.h"
#include "controller.h"
#include "cmsis_os2.h"

int main(void)
{
    /* First wake up the STM32, configure the clock, LEDs, and blue button. */
    Board_Init();
    /* Prepare RTX5; tasks cannot run until the kernel starts. */
    if (osKernelInitialize() != osOK) Error_Handler();
    /* Create the two worker threads, timer, and shared-data lock. */
    Controller_Start();
    /* Hand control to the RTOS scheduler: it chooses which task runs. */
    if (osKernelStart() != osOK) Error_Handler();
    /* Normally never reached: the RTOS keeps running its tasks. */
    for (;;) { }
}
