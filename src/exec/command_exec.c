// Command exec implementation 
#include "command_exec.h"
#include "stm32f1xx_hal.h"
#include <string.h>

void command_exec_apply(struct command_t *cmd) {
    if (strncmp(cmd->cmd, "RELAY_ON:", 9) == 0) {
        int relay = atoi(cmd->cmd + 9);
        // Assume GPIO for relay
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET); // Example
    }
    // TODO: More commands
}