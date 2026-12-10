#include "board.h"

#define LED_PORT GPIOD
#define GREEN GPIO_PIN_12
#define YELLOW GPIO_PIN_13
#define RED GPIO_PIN_14
#define WALK GPIO_PIN_15

static void SystemClock_Config(void);

void Board_Init(void)
{
    GPIO_InitTypeDef gpio = {0};
    HAL_Init();
    SystemClock_Config();
    SystemCoreClockUpdate();

    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio.Pin = GREEN | YELLOW | RED | WALK;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &gpio);

    /* B1 on PA0 is active-high on STM32F407 Discovery. */
    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_IT_RISING;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* Check IRQ priority against your RTX5 configuration. */
    HAL_NVIC_SetPriority(EXTI0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
    Board_Display(LIGHT_GREEN);
}

void Board_Display(LightState state)
{
    uint16_t on = 0;
    switch (state) {
        case LIGHT_GREEN:  on = GREEN; break;
        case LIGHT_YELLOW: on = YELLOW; break;
        case LIGHT_WALK:   on = RED | WALK; break;
        case LIGHT_CLEAR:  on = RED; break;
        default:           on = RED; break;
    }
    /* Set new lights before clearing old ones. In WALK->CLEAR, red stays on. */
    HAL_GPIO_WritePin(LED_PORT, on, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_PORT,
        (GREEN | YELLOW | RED | WALK) & (uint16_t)~on,
        GPIO_PIN_RESET);
}

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    osc.HSEState = RCC_HSE_ON;
    osc.PLL.PLLState = RCC_PLL_ON;
    osc.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    osc.PLL.PLLM = 8;
    osc.PLL.PLLN = 336;
    osc.PLL.PLLP = RCC_PLLP_DIV2;
    osc.PLL.PLLQ = 7;
    if (HAL_RCC_OscConfig(&osc) != HAL_OK) Error_Handler();
    clk.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
                    RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV4;
    clk.APB2CLKDivider = RCC_HCLK_DIV2;
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_5) != HAL_OK)
        Error_Handler();
}

void Error_Handler(void)
{
    __disable_irq();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOD, GREEN | YELLOW | WALK, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOD, RED, GPIO_PIN_SET);
    for (;;) { __NOP(); }
}
