# Pull Request Template 
## PR Template

Changes:
Tests passed:
```# SIMSecure — Embedded SIM Card Firewall & SMS Authenticator

## Implementation Choices
- Primary admin number format: E.164 (e.g., `+201234567890`), with placeholder in `config.h` as `ADMIN_NUMBER_PLACEHOLDER`.
- OTP expiry: 300 seconds, max one-time-use, implemented as single-use with timestamp validation.
- Per-number SMS rate limit: 5/hour; flood threshold: 30 messages in 5 minutes, configurable in `config.h`.
- Storage: 24LC256 EEPROM primary; internal flash fallback in storage.h with stubs.
- Cryptography: AES-GCM for authenticated encryption; placeholders for keys, provisioning via serial CLI.

## GitHub Repository File Tree
