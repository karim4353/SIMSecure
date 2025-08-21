// OTP implementation 
#include "otp.h"
#include "storage/storage.h"
#include <stdlib.h> // For rand
#include <string.h>
#include <time.h> // For timestamps

#define OTP_RING_START 0x0500
#define OTP_SLOT_SIZE 32
#define OTP_SLOTS 64
static uint8_t cur_slot = 0;

void otp_init(void) {
    srand(HAL_GetTick()); // Weak PRNG; TODO: Use better entropy
}

int otp_generate_for_number(const char *number, char out_otp[7]) {
    int otp_val = rand() % 1000000;
    snprintf(out_otp, 7, "%06d", otp_val);
    uint32_t expiry = HAL_GetTick() / 1000 + OTP_EXPIRY_SEC;
    uint8_t buf[OTP_SLOT_SIZE];
    strncpy((char*)buf, number, 15);
    strncpy((char*)buf + 15, out_otp, 7);
    memcpy(buf + 22, &expiry, 4);
    buf[26] = 0; // Used flag
    storage_write(OTP_RING_START + cur_slot * OTP_SLOT_SIZE, buf, OTP_SLOT_SIZE);
    cur_slot = (cur_slot + 1) % OTP_SLOTS;
    return 0;
}

bool otp_validate(const char *number, const char *otp) {
    for (int i = 0; i < OTP_SLOTS; i++) {
        uint8_t buf[OTP_SLOT_SIZE];
        storage_read(OTP_RING_START + i * OTP_SLOT_SIZE, buf, OTP_SLOT_SIZE);
        if (strncmp((char*)buf, number, 15) == 0 && strncmp((char*)buf + 15, otp, 6) == 0 && buf[26] == 0) {
            uint32_t expiry;
            memcpy(&expiry, buf + 22, 4);
            if (HAL_GetTick() / 1000 < expiry) {
                buf[26] = 1; // Mark used
                storage_write(OTP_RING_START + i * OTP_SLOT_SIZE, buf, OTP_SLOT_SIZE);
                return true;
            }
        }
    }
    return false;
}