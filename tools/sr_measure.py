"""Measure the pulse widths in a PulseView capture (.sr).

    python tools/sr_measure.py docs/tests/T4_0x00.sr

For every channel that changes: signal frequency and the shortest, mean and
longest high and low times. The first and last (cut) pulses are left out.
"""
import configparser
import re
import sys
import zipfile


def load(path):
    """Return (sample rate in Hz, list of channel names, samples as bytes)."""
    with zipfile.ZipFile(path) as z:
        meta = configparser.ConfigParser()
        meta.read_string(z.read("metadata").decode())
        dev = meta["device 1"]
        if int(dev["unitsize"]) != 1:
            sys.exit("only 8-channel captures are supported")
        num, unit = re.match(r"([\d.]+)\s*(\w+)", dev["samplerate"]).groups()
        rate = float(num) * {"hz": 1, "khz": 1e3, "mhz": 1e6}[unit.lower()]
        names = {int(k[5:]) - 1: v for k, v in dev.items() if re.fullmatch(r"probe\d+", k)}
        base = dev["capturefile"]
        parts = [n for n in z.namelist() if re.fullmatch(re.escape(base) + r"(-\d+)?", n)]
        parts.sort(key=lambda n: int(n.rsplit("-", 1)[1]) if n != base else 0)
        return rate, names, b"".join(z.read(n) for n in parts)


def pulses(data, bit):
    """Return [(level, length in samples), ...] for one channel."""
    line = data.translate(bytes((i >> bit) & 1 for i in range(256)))
    return [(m[0][0], len(m[0])) for m in re.finditer(rb"\x00+|\x01+", line)]


def main():
    rate, names, data = load(sys.argv[1])
    print(f"{rate / 1e6:g} MHz, {len(data)} samples, {len(data) / rate * 1e3:.1f} ms")
    for bit, name in sorted(names.items()):
        p = pulses(data, bit)[1:-1]
        if len(p) < 3:
            continue
        p = p[:len(p) // 2 * 2]                      # whole periods only
        print(f"{name}: {rate * (len(p) / 2) / sum(n for _, n in p):.2f} Hz")
        for level, text in ((1, "high"), (0, "low")):
            t = [n / rate * 1e6 for lv, n in p if lv == level]
            print(f"  {text:4}  min {min(t):8.3f}  mean {sum(t) / len(t):8.3f}"
                  f"  max {max(t):8.3f} us  ({len(t)} pulses)")


if __name__ == "__main__":
    main()
