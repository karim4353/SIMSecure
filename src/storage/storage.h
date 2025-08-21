// Storage header 
#ifndef STORAGE_H
#define STORAGE_H

void storage_init(void);
int storage_read(uint16_t addr, uint8_t *buf, size_t len);
int storage_write(uint16_t addr, const uint8_t *buf, size_t len);

// Fallback to flash if no EEPROM
#ifdef NO_EEPROM
int flash_read(...); // Stub
#endif

#endif