// SMS parser header 
#ifndef SMS_PARSER_H
#define SMS_PARSER_H

struct sms_command_t {
    char number[16];
    char otp[7];
    char cmd[32];
};

int sms_parse(const char *sms_text, struct sms_command_t *cmd);

#endif