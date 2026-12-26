"""Step 0.3: send 1000 random characters and check that the same text comes back.

    python tools/uart_echo_test.py            list the serial ports
    python tools/uart_echo_test.py COM5       run the test
"""
import argparse
import random
import string
import sys
import time

import serial
from serial.tools import list_ports


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("port", nargs="?")
    ap.add_argument("--count", type=int, default=1000)
    ap.add_argument("--baud", type=int, default=115200)
    args = ap.parse_args()

    if not args.port:
        for p in list_ports.comports():
            print(p.device, "-", p.description)
        return 0

    sent = "".join(random.choices(string.ascii_letters + string.digits + " .,!?/-",
                                  k=args.count)).encode()
    with serial.serial_for_url(args.port, args.baud, timeout=0.2) as ser:
        time.sleep(0.2)
        ser.reset_input_buffer()
        ser.write(sent)
        got = b""
        deadline = time.monotonic() + 2 + 2 * args.count * 10 / args.baud
        while len(got) < len(sent) and time.monotonic() < deadline:
            got += ser.read(len(sent) - len(got))
        got += ser.read(16)     # anything extra is also an error

    if got == sent:
        print(f"PASS: {len(got)}/{len(sent)} characters came back unchanged")
        return 0
    bad = next((i for i, (a, b) in enumerate(zip(sent, got)) if a != b),
               min(len(sent), len(got)))
    print(f"FAIL: sent {len(sent)}, received {len(got)}, first difference at {bad}")
    print("  sent    :", sent[bad:bad + 20])
    print("  received:", got[bad:bad + 20])
    return 1


if __name__ == "__main__":
    sys.exit(main())
