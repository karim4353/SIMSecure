// AES wrapper header 
#ifndef AES_WRAPPER_H
#define AES_WRAPPER_H

// Placeholders
extern uint8_t aes_key[16];
extern uint8_t hmac_key[32];

int aes_encrypt(const uint8_t *plain, size_t plain_len, uint8_t *cipher, size_t *cipher_len);
int aes_decrypt(const uint8_t *cipher, size_t cipher_len, uint8_t *plain, size_t *plain_len);
bool hmac_verify(const uint8_t *data, size_t data_len, const uint8_t *hmac);

#endif