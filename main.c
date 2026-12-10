#include "board.h"
#include "controller.h"
#include "cmsis_os2.h"

int main(void)
{
    Board_Init();
    if (osKernelInitialize() != osOK) Error_Handler();
    Controller_Start();
    if (osKernelStart() != osOK) Error_Handler();
    for (;;) { }
}
