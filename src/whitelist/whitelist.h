// Whitelist header 
#ifndef WHITELIST_H
#define WHITELIST_H

void whitelist_init(void);
bool whitelist_is_allowed(const char *number);
int whitelist_add(const char *number);
int whitelist_remove(const char *number);

#endif