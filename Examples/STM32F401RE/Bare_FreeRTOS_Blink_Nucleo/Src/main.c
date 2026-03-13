#include "stm32f4xx.h"   // CMSIS device header
#include "FreeRTOS.h"
#include "task.h"

/* ---------- LED Task ---------- */
void LedTask(void *pvParameters)
{
    while (1)
    {
        GPIOA->ODR ^= (1U << 5);         // Toggle PA5 (LD2 LED)
        vTaskDelay(pdMS_TO_TICKS(500));  // 500 ms delay
    }
}

int main(void)
{
    /* 1. Enable GPIOA clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* 2. Configure PA5 as output */
    GPIOA->MODER &= ~(3U << (5 * 2));    // Clear mode bits
    GPIOA->MODER |=  (1U << (5 * 2));    // Set as output mode

    GPIOA->PUPDR &= ~(3U << (5 * 2));    // No pull-up / pull-down

    /* 3. Create FreeRTOS task */
    xTaskCreate(
        LedTask,     // Task function
        "LED",       // Task name
        256,         // Stack size
        NULL,        // Parameters
        1,           // Priority
        NULL         // Task handle
    );

    /* 4. Start scheduler */
    vTaskStartScheduler();

    while (1); // Should never reach here
}
