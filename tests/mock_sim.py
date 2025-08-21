# Python mock SIM800L 
import pty
import os
import select
import time

# Simulate SIM800L over pseudo-serial
master, slave = pty.openpty()
print(f"Connect to {os.ttyname(slave)}")

def simulate_response(cmd):
    if "AT+CMGR" in cmd:
        return "+CMGR: \"REC UNREAD\",\"+1234567890\",,\"RELAY_ON:1 otp:123456\"\r\nOK\r\n"
    elif "AT+CMGS" in cmd:
        return "> "  # Wait for message
    return "OK\r\n"

while True:
    r, _, _ = select.select([master], [], [])
    if r:
        data = os.read(master, 1024).decode()
        print(f"Received: {data.strip()}")
        resp = simulate_response(data)
        os.write(master, resp.encode())
        if "CTRL+Z" in data:  # Sim end of SMS
            print("SMS sent")

# Test cases
def test_otp():
    # Send AT for GEN_OTP, check response
    pass

# TODO: Implement full tests: OTP, authorized, unauthorized, flood
# Run: python mock_sim.py & minicom -D /dev/pts/X