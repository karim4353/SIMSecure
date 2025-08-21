// EEPROM driver 
#include "storage.h"
#include "stm32f1xx_hal.h"

I2C_HandleTypeDef hi2c1;

void storage_init(void) {
    __HAL_RCC_I2C1_CLK_ENABLE();
    // GPIO PB6/PB7 init
    hi2c1.Instance = I2C1;
    hi2c1.Init.ClockSpeed = 100000;
    HAL_I2C_Init(&hi2c1);
}

int storage_read(uint16_t addr, uint8_t *buf, size_t len) {
    uint8_t addr_buf[2] = {addr >> 8, addr & 0xFF};
    HAL_I2C_Master_Transmit(&hi2c1, 0xA0, addr_buf, 2, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, 0xA0, buf, len, HAL_MAX_DELAY);
    return 0;
}

int storage_write(uint16_t addr, const uint8_t *buf, size_t len) {
    uint8_t *tx = malloc(2 + len);
    tx[0] = addr >> 8; tx[1] = addr & 0xFF;
    memcpy(tx + 2, buf, len);
    HAL_I2C_Master_Transmit(&hi2c1, 0xA0, tx, 2 + len, HAL_MAX_DELAY);
    free(tx);
    return 0;
}