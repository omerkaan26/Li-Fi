# Weekly log

## Week 1

- Done: transmitter firmware (UART, frame, CRC-32, Manchester) and the LED driver on a breadboard. The LED follows text typed on the PC.
- Measured: 10 kbps bit timing, 3 of 3 correct frames at PA0, LED average current 91–106 mA. Details: [progress report 1](../progress_report_1.md) and [test plan](../tests/tx_plan.md).
- Problems: the Nucleo's old ST-LINK ignores `.hex` files, so we copy the `.bin` file instead. Keil's STM32F4 pack version 3 has no register headers, so ST's files are in `firmware/tx/cmsis/`.
- Next: oscilloscope measurements of the LED driver, then the receiver circuit.
