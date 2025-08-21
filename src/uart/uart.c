// UART implementation 
#include "uart.h"
#include "stm32f1xx_hal.h"

UART_HandleTypeDef huart1; // For SIM

#define RING_BUF_SIZE 512
static uint8_t ring_buf[RING_BUF_SIZE];
static volatile uint16_t head, tail;

void uart_init(void) {
    __HAL_RCC_USART1_CLK_ENABLE();
    // GPIO init for PA9/PA10
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    // Similar for RX

    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    HAL_UART_Init(&huart1);

    // Enable IRQ
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
}

void USART1_IRQHandler(void) {
    uint8_t byte;
    if (HAL_UART_Receive(&huart1, &byte, 1, 0) == HAL_OK) {
        ring_buf[head] = byte;
        head = (head + 1) % RING_BUF_SIZE;
    }
}

int uart_send(const char *data, size_t len) {
    return HAL_UART_Transmit(&huart1, (uint8_t*)data, len, HAL_MAX_DELAY);
}

int uart_recv(char *buf, size_t len, uint32_t timeout_ms) {
    uint32_t start = HAL_GetTick();
    size_t i = 0;
    while (i < len && (HAL_GetTick() - start < timeout_ms)) {
        if (head != tail) {
            buf[i++] = ring_buf[tail];
            tail = (tail + 1) % RING_BUF_SIZE;
        }
    }
    return i;
}