# SECURITY.md

## Provisioning
- Keys: Write AES/HMAC keys to EEPROM offset 0x1900 via debug CLI offline.
- Admin: Set in config.h, reflash.
- Practices: Use SIM PIN, physical tamper protection, monitor logs.

## Limitations
- SMS not end-to-end encrypted natively.
- Weak PRNG; upgrade to hardware RNG.
- No anti-replay without timestamps.