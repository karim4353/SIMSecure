// OTP header 
#ifndef OTP_H
#define OTP_H

/**
 * OTP Module.
 * Purpose: Generate/validate 6-digit OTPs with expiry.
 * Inputs: Number for association.
 * Outputs: OTP string.
 * Persistent: Ring buffer in storage.
 * Errors: Expired, used, no slot.
 * Timing: Generate <1ms.
 */

void otp_init(void);
int otp_generate_for_number(const char *number, char out_otp[7]);
bool otp_validate(const char *number, const char *otp);

#endif