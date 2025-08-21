// AES wrapper implementation 
#include "aes_wrapper.h"
// TODO: Include tiny-AES or STM32 crypto lib
// Stub for now

uint8_t aes_key[16] = {0x00 /* Placeholder, provision via SECURITY.md */};
uint8_t hmac_key[32] = {0x00};

int aes_encrypt(const uint8_t *plain, size_t plain_len, uint8_t *cipher, size_t *cipher_len) {
    // TODO: AES-128-CBC impl
    return 0;
}

// Similar for decrypt, hmac

bool hmac_verify(const uint8_t *data, size_t data_len, const uint8_t *hmac) {
    // TODO: HMAC-SHA256
    return true;
}