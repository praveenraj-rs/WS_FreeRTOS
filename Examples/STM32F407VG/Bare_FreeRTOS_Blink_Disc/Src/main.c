#include "stm32f4xx.h"   // CMSIS device header
#include "FreeRTOS.h"
#include "task.h"

/* ---------- LED Task ---------- */
void LedTask(void *pvParameters)
{
    while (1)
    {
        GPIOD->ODR ^= (1U << 12);        // Toggle PD12 (Green LED)
        vTaskDelay(pdMS_TO_TICKS(500));  // 500 ms delay
    }
}

int main(void)
{
    /* 1. Enable GPIOD clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;

    /* 2. Configure PD12 as output */
    GPIOD->MODER &= ~(3U << (12 * 2));   // Clear mode bits
    GPIOD->MODER |=  (1U << (12 * 2));   // Set as output

    GPIOD->PUPDR &= ~(3U << (12 * 2));   // No pull-up / pull-down

    /* 3. Create FreeRTOS task */
    xTaskCreate(
        LedTask,     // Task function
        "LED",       // Task name
        256,         // Stack size (words)
        NULL,        // Parameters
        1,           // Priority
        NULL         // Task handle
    );

    /* 4. Start scheduler */
    vTaskStartScheduler();

    while (1); // Should never reach here
}
