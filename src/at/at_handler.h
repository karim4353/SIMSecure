// AT handler header 
#ifndef AT_HANDLER_H
#define AT_HANDLER_H

/**
 * AT Handler.
 * Purpose: Send AT cmds to SIM800L, parse responses.
 * Inputs: Command string.
 * Outputs: Response buffer.
 * Persistent: None.
 * Errors: Timeout, ERROR response.
 * Timing: 1-5s timeouts.
 */

int at_send_command(const char *cmd, char *resp_buf, size_t resp_buf_len, uint32_t timeout_ms);
int sms_send(const char *to, const char *message);
int at_check_sms(char *buf, size_t len); // Poll for new SMS

#endif