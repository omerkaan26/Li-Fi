"""Find and check Li-Fi frames in a PulseView capture (.sr).

    python tools/sr_decode.py docs/tests/T6_Hello.sr          (channel D0)
    python tools/sr_decode.py capture.sr --channel 1
    python tools/sr_decode.py light.sr --light            (comparator output)

Decodes the Manchester signal with the receiver's rules (300-500 ticks of
125 ns = half bit, 600-1000 = full bit) and works out the CRC on its own, so
it checks the transmitter independently.
"""
import argparse
import sys

from sr_measure import load, pulses

TYPES = ("text", "command", "test", "heartbeat")


def crc32(data):
    """CRC-32/MPEG-2, padded with 0x00 to a multiple of 4."""
    data = data + bytes(-len(data) % 4)
    crc = 0xFFFFFFFF
    for b in data:
        crc ^= b << 24
        for _ in range(8):
            crc = (crc << 1 ^ (0x04C11DB7 if crc >> 31 else 0)) & 0xFFFFFFFF
    return crc


def decode_burst(widths):
    """widths: [(level, us), ...] of one burst, starting with its first pulse."""
    half = []
    for i, (level, us) in enumerate(widths):
        ticks = us * 8
        if 300 <= ticks <= 500:
            half += [level]
        elif 600 <= ticks <= 1000:
            half += [level] * 2
        else:
            return None, f"bad pulse {us:.1f} us at position {i}"
    if len(half) % 2:                       # the last low half joins the idle level
        half.append(0)
    bits = ""
    for a, b in zip(half[::2], half[1::2]):
        if a == b:
            return None, "missing edge in the middle of a bit"
        bits += "0" if a else "1"           # high->low = 0, low->high = 1
    return bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits) // 8 * 8, 8)), None


def halves(bits):
    return "".join("10" if b == "0" else "01" for b in bits)


# Last preamble byte + sync word, as half bits
SYNC = halves(f"{0x55D391:024b}")


def light_frames(p):
    """Frames in the comparator signal: yields (start in ms, bytes, error).

    The first preamble bits can be distorted while the high-pass filter
    settles, so this looks for the sync word, as the receiver will do.
    """
    runs, cur, t = [], [], 0.0                  # run: [(level, time in us), ...]
    for level, us in p:
        ticks = us * 8
        n = 1 if 300 <= ticks <= 500 else 2 if 600 <= ticks <= 1000 else 0
        if n:
            cur += [(level, t)] * n
        else:
            if level == 0 and ticks > 1000:     # LED off: the last low half
                cur.append((0, t))
            runs.append(cur)
            cur = []
        t += us
    runs.append(cur)
    for run in runs:
        s = "".join(str(lv) for lv, _ in run)
        at = s.find(SYNC)
        while at >= 0:
            body, raw = s[at + len(SYNC):], bytearray.fromhex("d391")
            for i in range(0, len(body) - 15, 16):
                pairs = [body[j:j + 2] for j in range(i, i + 16, 2)]
                if "00" in pairs or "11" in pairs:
                    break
                raw.append(int("".join("0" if x == "10" else "1" for x in pairs), 2))
                if len(raw) == 8 + (raw[2] & 0x3F):
                    break
            full = len(raw) > 2 and len(raw) == 8 + (raw[2] & 0x3F)
            ok = full and crc32(bytes(raw[:-4])) == int.from_bytes(raw[-4:], "big")
            yield run[at][1] / 1000, bytes(raw), None if ok else "bad CRC" if full else "cut"
            at = s.find(SYNC, at + 1)


def light_main(p):
    good = total = 0
    for start, raw, err in light_frames(p):
        total += 1
        good += not err
        what = f"FAIL, {err}" if err else (f"PASS: {TYPES[raw[2] >> 6]}, seq {raw[3]},"
                                           f" {raw[4:-4].decode('ascii', 'replace')!r}")
        print(f"frame {total} at {start:.2f} ms: {what}\n    {raw.hex(' ')}")
    print(f"{good} good frame(s) of {total} sync word(s)")
    return 0 if total and good == total else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("--channel", type=int, default=0)
    ap.add_argument("--light", action="store_true",
                    help="signal comes from the light receiver, not from PA0")
    args = ap.parse_args()

    rate, _, data = load(args.file)
    bursts, cur, t = [], [], 0.0
    p = [(lv, n / rate * 1e6) for lv, n in pulses(data, args.channel)]
    if args.light:
        return light_main(p)
    if p and p[0][0]:
        print("warning: the signal is high at the start, the first burst may be cut")
    for i, (level, us) in enumerate(p):
        if level == 0 and (us > 300 or i in (0, len(p) - 1)):   # idle: LED off
            if cur:
                bursts.append(cur)
            cur = []
        else:
            if not cur:
                start = t
            cur = cur + [(level, us)] if cur else [("start", start), (level, us)]
        t += us

    good = 0
    for i, b in enumerate(bursts, 1):
        start, widths = b[0][1], b[1:]
        raw, err = decode_burst(widths)
        print(f"burst {i} at {start / 1000:.2f} ms:", end=" ")
        if err:
            print("FAIL,", err)
            continue
        dur = len(raw) * 0.8
        length = raw[6] & 0x3F if len(raw) > 6 else 0
        if raw[:6] != bytes.fromhex("55555555d391") or len(raw) != 12 + length:
            print("FAIL, bad header or length:", raw.hex(" "))
            continue
        ok = crc32(raw[4:-4]) == int.from_bytes(raw[-4:], "big")
        good += ok
        measured = sum(us for _, us in widths) / 1000
        print(f"{'PASS' if ok else 'FAIL, bad CRC'}: {TYPES[raw[6] >> 6]}, seq {raw[7]},"
              f" {raw[8:-4].decode('ascii', 'replace')!r}, {len(raw)} bytes,"
              f" {measured:.3f} ms (expected {dur:.1f})")
        print("   ", raw.hex(" "))
    print(f"{good} good frame(s) of {len(bursts)} burst(s)")
    return 0 if bursts and good == len(bursts) else 1


if __name__ == "__main__":
    sys.exit(main())
