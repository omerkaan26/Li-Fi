# Tools

PC-side scripts (Python 3; the UART ones need `pyserial`).

| Script | Use |
|---|---|
| `uart_echo_test.py` | Sends 1000 characters and checks that they come back (step 0.3) |
| `sr_measure.py` | Frequency and pulse widths in a PulseView capture |
| `sr_decode.py` | Finds Li-Fi frames in a PulseView capture and checks their CRC; `--light` for the output of the light receiver |
