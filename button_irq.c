#include "stm32f4xx_hal.h"
#include "controller.h"

/* If EXTI0_IRQHandler already exists in stm32f4xx_it.c,
   move this body there and do not compile duplicate handlers. */
void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

void HAL_GPIO_EXTI_Callback(uint16_t pin)
{
    if (pin == GPIO_PIN_0)
        Controller_ButtonISR();
}
