# Transmitter firmware (STM32 Nucleo-F446RE)

CMSIS register-level code, no HAL. USART2 receives text from the PC, the CRC unit adds CRC-32, the TIM2 interrupt sends Manchester bits on PA0.

**Now in the code:** a line typed on the PC is sent as a frame, three times. Text becomes a text frame; a line that starts with `/` becomes a command frame.

Lines that start with `#` are test commands and are not sent:

| Command | Effect |
|---|---|
| `#0` | repeat 0x00 (10 kHz on PA0) |
| `#5` | repeat 0x55 (5 kHz on PA0) |
| `#stop` | stop repeating |
| `#crc` | CRC unit test, must print `0x02EE681B PASS` |

## Build and flash

1. Install Keil µVision 5 with the packs `Keil.STM32F4xx_DFP` 3.1.1 and `ARM.CMSIS` 6.4.0.
2. Open `lifi_tx.uvprojx` and press F7.
3. Copy `Objects/lifi_tx.bin` to the board's USB drive (`NOD_F446RE`). Our board's ST-LINK ignores the `.hex` file. To use Load (F8) instead, first select *ST-Link Debugger* in Options for Target → Debug.

`cmsis/` holds ST's register headers and startup file (from [cmsis-device-f4](https://github.com/STMicroelectronics/cmsis-device-f4), Apache-2.0), because pack version 3 no longer contains them.

## Pins used

| Pin | Use |
|---|---|
| PA0 | Manchester output to the LED driver |
| PA2 / PA3 | USART2 to the ST-LINK virtual COM port, 115200 8N1 |
| PA5 | LD2 |
| PC0 | Debug pin, high while the TIM2 interrupt runs |

## Tests

Steps, pass limits and results are in [docs/tests/tx_plan.md](../../docs/tests/tx_plan.md). Steps T2 and T3 were done with the phase 0 echo program, an earlier version of this firmware that sends back every character.
