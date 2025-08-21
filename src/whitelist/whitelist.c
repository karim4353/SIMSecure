// Whitelist implementation 
#include "whitelist.h"
#include "storage/storage.h"
#include <string.h>

#define WL_START 0x0100
#define WL_ENTRY_SIZE 16
#define WL_MAX 256

void whitelist_init(void) {
    // No-op; assume pre-provisioned
}

bool whitelist_is_allowed(const char *number) {
    for (int i = 0; i < WL_MAX; i++) {
        char buf[WL_ENTRY_SIZE];
        storage_read(WL_START + i * WL_ENTRY_SIZE, (uint8_t*)buf, WL_ENTRY_SIZE);
        if (strncmp(buf, number, 15) == 0) return true;
    }
    return false;
}

int whitelist_add(const char *number) {
    // Find free slot
    for (int i = 0; i < WL_MAX; i++) {
        char buf[WL_ENTRY_SIZE] = {0};
        storage_read(WL_START + i * WL_ENTRY_SIZE, (uint8_t*)buf, WL_ENTRY_SIZE);
        if (buf[0] == 0) {
            strncpy(buf, number, 15);
            storage_write(WL_START + i * WL_ENTRY_SIZE, (uint8_t*)buf, WL_ENTRY_SIZE);
            return 0;
        }
    }
    return -1; // Full
}

// Similar for remove
int whitelist_remove(const char *number) {
    // TODO
    return 0;
}