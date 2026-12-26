# Progress report 1: transmitter

**Project:** Li-Fi, sending text and commands with visible light
**Team:** Ömer Kaan Avşar, Barış Daşdemir
**Date:** 26 December 2026

## Summary

The transmitter works on a breadboard. A line typed on the PC becomes a frame with a CRC-32, is Manchester coded at 10 kbps, and switches a 1 W white LED at full current. We checked the bits at the output pin of the microcontroller with a logic analyser: three of three frames were correct.

The light itself has not been received or decoded yet. The receiver is the next part of the project. The peak LED current and the switching speed still have to be measured with an oscilloscope.

## What works

```
PC terminal -> USART2 -> frame + CRC-32 -> Manchester (TIM2) -> PA0 -> TC4427 -> IRLZ34N -> LED
```

- **Firmware:** STM32 Nucleo-F446RE at 180 MHz, written at register level with CMSIS, no HAL.
- **Input:** text from the PC through USART2 with interrupts. A line that starts with `/` is sent as a command frame.
- **Frame:** preamble, sync, type, sequence number, up to 32 bytes of data and a CRC-32 from the hardware CRC unit. Each message is sent three times.
- **Bit timing:** the TIM2 interrupt runs every 50 µs (half a bit).
- **LED driver:** TC4427 gate driver, IRLZ34N MOSFET and a BC546 current limit with a 3.3 Ω resistor. Layout: [T7_led_driver_breadboard.png](../hardware/T7_led_driver_breadboard.png) (labels in Turkish).

## Measured results

All tests were done on 26 December 2026. Steps and pass limits are in [tx_plan.md](tests/tx_plan.md).

| Test | Limit | Measured | Result |
|---|---|---|---|
| Clock, debug pin | 500 Hz ±1 % | 500.1 Hz | Pass |
| UART echo, 1000 characters | no loss | 1000/1000 | Pass |
| Manchester, 0x00 repeated | 10 kHz | 10000.01 Hz | Pass |
| Manchester, 0x55 repeated | 5 kHz | 5000.01 Hz | Pass |
| Half bit | 50 µs ±0.5 % | 49.96–50.04 µs | Pass |
| Interrupt time, without entry and exit | < 2 µs | 0.23 µs, max 0.38 µs | Pass |
| CRC-32 test vector | 0x02EE681B | 0x02EE681B | Pass |
| Typed `hello`, decoded from the capture | 3 correct frames | 3 of 3, CRC correct | Pass |
| Frame length for 5 characters | 13.6 ms | 13.55 ms from first to last edge | Pass |
| LED average current, 0x00 repeated | about 99 mA | 102 mA | Agrees, driver test still open |

- The logic analyser captures are in [docs/tests](tests/). `tools/sr_decode.py` decodes a capture and works out the CRC separately from the firmware.
- The LED current comes from the DC voltage on the 3.3 Ω resistor. The multimeter read 0.337 V, so 0.337 V / 3.3 Ω = 102 mA. The LED ran for 45 s from the Nucleo's 5 V pin and the board did not reset.

<img src="tests/T7_led_current.jpg" width="420" alt="LED on at full current, multimeter reads 0.337 V">

*The transmitter sending 0x00 at full current: Nucleo, LED driver on the breadboard, LED on its star board, and the multimeter on the 3.3 Ω resistor.*

## Changes since the proposal

| Part | Proposal | Now | Reason |
|---|---|---|---|
| Transmitter board | Blue Pill, ST-Link, Arduino Nano | STM32 Nucleo-F446RE | We already had it; its ST-LINK also gives the PC serial port |
| MOSFET | IRLZ44N | IRLZ34N | IRLZ44N was out of stock |
| Current limit transistor | BC547 | BC546 | Same job, same pin order |

## Still open

1. Peak LED current (limit 212 mA) and light edges (under 2 µs), with an oscilloscope.
2. LED always on for 1 minute, with a current-limited lab supply.
3. LED current measured by the microcontroller (ADC1 on PA1); this code is not written yet.
4. Heartbeat frame every second when nothing is sent; not written yet.

## Next

1. Finish the open driver measurements in the lab.
2. Build the receiver circuit and test it with the transmitter.
3. Decode the signal on the receiver board and show the first text on the screen.
