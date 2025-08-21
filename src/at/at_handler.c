// AT handler implementation 
#include "at_handler.h"
#include "uart/uart.h"
#include <string.h>
#include <stdio.h>

int at_send_command(const char *cmd, char *resp_buf, size_t resp_buf_len, uint32_t timeout_ms) {
    char full_cmd[128];
    snprintf(full_cmd, sizeof(full_cmd), "%s\r\n", cmd);
    uart_send(full_cmd, strlen(full_cmd));

    int len = uart_recv(resp_buf, resp_buf_len, timeout_ms);
    if (len > 0 && strstr(resp_buf, "OK")) return 0;
    return -1; // Error
}

int sms_send(const char *to, const char *message) {
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "AT+CMGS=\"%s\"", to);
    at_send_command(cmd, NULL, 0, 1000);
    uart_send(message, strlen(message));
    uart_send("\x1A", 1); // CTRL+Z
    return 0; // TODO: Check response
}

// TODO: Implement at_check_sms with AT+CMGL or interrupt
int at_check_sms(char *buf, size_t len) {
    return at_send_command("AT+CMGR=1", buf, len, 2000); // Example, read first
}