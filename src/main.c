// main.c - Entry point 
/**
 * Main entry point.
 * Purpose: Initialize peripherals, poll/process SMS in loop.
 * Persistent state: None directly; uses modules.
 * Error cases: Init failures -> halt with LED blink.
 * Timing: Main loop ~100ms tick.
 */

#include "config.h"
#include "uart/uart.h"
#include "at/at_handler.h"
#include "sms/sms_parser.h"
#include "storage/storage.h"
#include "whitelist/whitelist.h"
#include "auth/otp.h"
#include "firewall/firewall.h"
#include "exec/command_exec.h"
#include "stm32f1xx_hal.h" // Assume HAL included

int main(void) {
    HAL_Init();
    uart_init(); // UART for SIM and debug
    storage_init(); // EEPROM
    whitelist_init();
    otp_init();
    firewall_init();
    at_init();

    while (1) {
        // Poll for new SMS (or use interrupt if pinned)
        char buf[256];
        if (at_check_sms(buf, sizeof(buf))) { // Custom func, see at_handler
            struct sms_command_t cmd;
            if (sms_parse(buf, &cmd) == 0) {
                if (firewall_check(cmd.number) && whitelist_is_allowed(cmd.number)) {
                    if (otp_validate(cmd.number, cmd.otp)) {
                        command_exec_apply(&cmd);
                        sms_send(cmd.number, "Success");
                    } else {
                        sms_send(ADMIN_NUMBER, "Invalid OTP");
                    }
                } else {
                    sms_send(ADMIN_NUMBER, "Unauthorized");
                }
            }
        }
        HAL_Delay(100);
    }
}