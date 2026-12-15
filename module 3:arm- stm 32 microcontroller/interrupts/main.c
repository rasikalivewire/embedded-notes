
#include "main.h"

/* Private variables */
uint8_t led_state = 0;

/* Function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int main(void)
{
    /* Initialize HAL library */
    HAL_Init();

    /* Configure system clock */
    SystemClock_Config();

    /* Initialize GPIO */
    MX_GPIO_Init();

    /* Main loop */
    while (1)
    {
        /* CPU waits for interrupt */
    }
}

/* External Interrupt Callback */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_13)
    {
        /* Toggle LED state */
        led_state = !led_state;

        HAL_GPIO_WritePin(GPIOA,
                          GPIO_PIN_5,
                          (GPIO_PinState)led_state);
    }
}

/* GPIO Initialization */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIO clocks */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    /* LED initial state OFF */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

    /* Configure PA5 as output */
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* Configure PC13 as External Interrupt */
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* Enable EXTI interrupt */
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/*STM32CubeIDE configuration
Step 1: Configure GPIO

Open your .ioc file.
- Select PC13.
- Configure as GPIO_EXTI13.
- Trigger detection: Falling Edge.
- Enable GPIO EXTI line 15_10 in NVIC settings.
Step 2: Configure LED
- Select PA5.
- Configure as GPIO_Output.
- Output level: Low.
- Output mode: Push-Pull.
Step 3: NVIC

Enable:

EXTI line [15:10] interrupts*/
