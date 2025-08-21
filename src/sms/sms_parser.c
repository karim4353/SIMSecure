// SMS parser implementation 
#include "sms_parser.h"
#include <string.h>
#include <stdio.h>

// Assume sms_text is "+CMGR: ... ,\"+1234567890\",...,\"RELAY_ON:1 otp:123456\""

int sms_parse(const char *sms_text, struct sms_command_t *cmd) {
    // Simple string parse; TODO: Use regex-like or strtok
    char *num_start = strstr(sms_text, "\"+");
    if (num_start) strncpy(cmd->number, num_start + 1, 15);
    char *body_start = strstr(sms_text, "\",\"") + 3; // Approximate
    sscanf(body_start, "%s otp:%s", cmd->cmd, cmd->otp);
    return 0;
}