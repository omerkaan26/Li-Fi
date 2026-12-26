# Transmitter test plan (Nucleo-F446RE)

One step at a time: a step is done only when its measurement passes. Then write the result, save the evidence (screenshot or photo) in this folder and commit.

T0–T6 need only the board, a USB cable and the logic analyser. T7–T8 need the lab.

| Step | What is tested | How | Pass | Result |
|---|---|---|---|---|
| T0 | Board and USB | Plug the board into the PC | COM port and `NOD_F446RE` drive appear | Pass, 2026-12-26 (COM8) |
| T1 (0.1) | Flash, blink | Load `lifi_tx.bin`, watch LD2 | LD2 changes every 500 ms | Pass, 2026-12-26: LD2 blinks (checked by eye); boot message SYSCLK = 180000000 Hz OK |
| T2 (0.1) | Clock | Analyser CH1 on PC0 (header A5) | 500 Hz ±1 % (495–505 Hz) | Pass, 2026-12-26: 500.1 Hz ([capture](T2_clock_500Hz.png)) |
| T3 (0.3) | UART | `python tools/uart_echo_test.py COMx` | `PASS: 1000/1000` | Pass, 2026-12-26: 1000/1000 |
| T4 (1.1) | Manchester on PA0 (header A0) | Type `#0`, then `#5`; CH1 on PA0, CH2 on PC0 (header A5), 24 MHz | 10 kHz, then 5 kHz; half bit 50 µs ±0.5 %; ISR < 2 µs | Pass, 2026-12-26: 10000.01 Hz and 5000.01 Hz; half bit 49.96–50.04 µs; ISR pulse 0.23 µs, max 0.38 µs, without entry and exit ([0x00](T4_0x00.sr), [0x55](T4_0x55.sr)) |
| T5 (1.2) | CRC unit | CRC of `D3 91 01 00` + `00..1F`, printed on the UART: type `#crc` | `0x02EE681B` | Pass, 2026-12-26: 0x02EE681B |
| T6 (1.3) | Text → frame × 3 | Type `Hello`, capture PA0, check with `python tools/sr_decode.py` | 3 frames, 13.6 ms each, bits decode to the typed text | Pass, 2026-12-26: typed `hello`, 3 of 3 frames correct, CRC correct, 13.55 ms from first to last edge (the last 0.05 ms is already low) ([capture](T6_Hello.sr)) |
| T7 (1.4) | LED driver | Breadboard; lab supply 5 V, limit 0.3 A; oscilloscope on the 3.3 Ω resistor | Peak 0.60–0.70 V, edges < 2 µs, ≤ 212 mA after 1 min on | Open. Low-current check done, 2026-12-26: Nucleo 5V pin, extra 100 Ω in series with the LED (about 20 mA, calculated); LED off with A0 open, on with the input at 3V3, and follows `#0`, `#stop` and typed text (checked by eye). Full current from the Nucleo 5V pin, sending 0x00 for 45 s: multimeter (DC) on the 3.3 Ω resistor read 0.337 V, so 102 mA average ([photo](T7_led_current.jpg)); no board reset. Peak, edges and 1 min always on still need the lab |
| T8 (1.5) | LED current by ADC | PA1, sending 0x00 | About 99 mA, within 5 % of the multimeter | |

**Gate 1:** text typed on the PC leaves the LED as 3 frames with the correct length.
