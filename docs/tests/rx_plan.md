# Receiver front end tests (BPW34, LM358, LM393)

Breadboard as in [RX_photodiode_breadboard.png](../../hardware/RX_photodiode_breadboard.png), powered from the Nucleo together with the transmitter. Logic analyser at 4 MHz: D0 = LM393 output, D1 = transmitter output PA0. All results are from 27 December 2026.

| Step | What is tested | Pass | Result |
|---|---|---|---|
| L0 | DC voltages, photodiode covered | Table values of the design | Pass after a fix: pin 1 and pin 7 of the LM358 were wrong at first |
| L1 | 0x00 repeated, received through light | 10 kHz, high and low 37.5–62.5 µs | Too close: high 75.4 µs, low 24.6 µs (too much light). Further away: Pass, high 50.1 µs, low 49.9 µs ([capture](L1_light_0x00.sr)) |
| L2 | Text `hello` through light | All frames correct | Pass: 12 of 12 frames, CRC correct ([capture](L2_light_hello.sr)), decoded on the PC with `python tools/sr_decode.py docs/tests/L2_light_hello.sr --light` |
| L3 | Hand between LED and photodiode | No frame | Pass: 0 of 12 frames ([capture](L1_blocked.sr)). Weak pulses in step with the LED remain: light that gets past the hand |
| L4 | Photodiode covered | D0 quiet | Not passed: 0 of 12 frames, but short pulses remain at the LED edges ([capture](L1_covered.sr)). They go the opposite way to light and come within 10 µs, so they are electrical coupling, not light |
| L5 (2.3) | `hello` at 10–50 cm, room light on | All frames correct; duty 50 % ±5 % | 327 of 327 frames correct. Duty passes from 20 to 50 cm; 57 % at 10 cm (table below) |
| L6 | Is there a shortcut through the wires? Random words (a new word and number in each message), only the photodiode cover changed between the captures | Covered: nothing; open: the sent words | Pass. Covered: 0 of 59 frames ([capture](L6_covered.sr)). Open: 57 of 57 frames, all 19 messages the same as the list saved on the PC ([capture](L6_open.sr)) |

## Distance test (L5)

Text `hello` sent about 9 times per second, 2.5 s captured at each distance, 47 kΩ feedback resistor, room light on. "Half bit" is the mean length of the short pulses at the LM393 output; the decoder accepts 37.5–62.5 µs.

| Distance | Correct frames | Half bit high | Half bit low | Capture |
|---|---|---|---|---|
| 10 cm | 65 / 65 | 57.4 µs | 42.5 µs | [d10](d10.sr) |
| 20 cm | 66 / 66 | 50.2 µs | 50.1 µs | [d20](d20.sr) |
| 30 cm | 66 / 66 | 50.2 µs | 49.9 µs | [d30](d30.sr) |
| 40 cm | 66 / 66 | 50.4 µs | 49.7 µs | [d40](d40.sr) |
| 50 cm | 64 / 64 | 50.7 µs | 49.3 µs | [d50](d50.sr) |

`sr_decode.py --light` reports one more sync word in d10 and d50: that frame is cut by the end of the capture and is not counted.

Not tested: room light off, other light sources close to the photodiode, more than 50 cm.

## Notes

- The LM393 output can go high when the LED is off. The receiver must look for the sync word and not trust the idle level.
- The distances of L1 to L4 were not measured.
- The 47 kΩ feedback resistor works from 10 to 50 cm. Change it to 22 kΩ only if the link must work closer than 10 cm.
- Repeat L4 when the receiver runs from the EasyMx board: the two circuits will then have separate supplies.
