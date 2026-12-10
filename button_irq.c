/*
 * button_irq.c
 * Interrupt bridge: forward the physical button press to the RTOS controller.
 * Educational STM32F407 Discovery / RTX5 project.
 */

#include "stm32f4xx_hal.h"
#include "controller.h"

/* If EXTI0_IRQHandler already exists in stm32f4xx_it.c,
   move this body there and do not compile duplicate handlers. */
/* CPU arrives here immediately when the PA0 interrupt fires. */
void EXTI0_IRQHandler(void)
{
    /* Let HAL clear/handle the interrupt and call its callback. */
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

/* HAL callback: only the blue button on PA0 should request a crossing. */
void HAL_GPIO_EXTI_Callback(uint16_t pin)
{
    if (pin == GPIO_PIN_0)
        Controller_ButtonISR();
}
