// UART header 
#ifndef UART_H
#define UART_H

/**
 * UART API.
 * Purpose: Interrupt-driven ring buffer for SIM comms.
 * Inputs: Data to send/receive.
 * Outputs: Status codes.
 * Persistent: Ring buffer state.
 * Errors: Overflow, timeout.
 * Timing: Baud 115200, real-time RX.
 */

void uart_init(void);
int uart_send(const char *data, size_t len);
int uart_recv(char *buf, size_t len, uint32_t timeout_ms);

#endif