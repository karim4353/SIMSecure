// Command exec header 
#ifndef COMMAND_EXEC_H
#define COMMAND_EXEC_H

struct command_t { // Alias to sms_command_t
    char cmd[32];
};

void command_exec_apply(struct command_t *cmd);

#endif