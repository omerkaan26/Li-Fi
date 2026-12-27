# Weekly log

## Week 1

- Done: transmitter firmware (UART, frame, CRC-32, Manchester) and the LED driver on a breadboard. The LED follows text typed on the PC. Light receiver circuit on a second breadboard; first text sent through light on 27 December, decoded on the PC.
- Measured: 10 kbps bit timing, 3 of 3 correct frames at PA0, LED average current 102 mA. Details: [progress report 1](../progress_report_1.md) and [test plan](../tests/tx_plan.md). Through light: 327 of 327 frames correct from 10 to 50 cm, none with the photodiode covered ([light tests](../tests/rx_plan.md)).
- Problems: the Nucleo's old ST-LINK ignores `.hex` files, so we copy the `.bin` file instead. Keil's STM32F4 pack version 3 has no register headers, so ST's files are in `firmware/tx/cmsis/`.
- Next: decode the signal on the receiver board; oscilloscope measurements of the LED driver.
