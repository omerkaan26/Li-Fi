# Li-Fi: Sending Text and Commands with Visible Light

Embedded Systems term project – Abdullah Gül University, Electrical-Electronics Engineering

**Team:** Ömer Kaan Avşar, Barış Daşdemir

## What it does

A user types a message on a PC. The transmitter (STM32 Nucleo-F446RE) sends it by switching an LED on and off very fast. The receiver (EasyMx PRO v7, STM32F107) reads the light with a photodiode, decodes the message and shows it on its TFT screen. If the message is a command, the receiver also controls a buzzer, a servo motor or a DC motor.

- Link: visible light, 10 kbps, 10–30 cm
- Coding: Manchester
- Frame: preamble (4 B) | sync 0xD391 (2 B) | type (1 B) | sequence (1 B) | data (up to 32 B) | CRC-32 (4 B)
- Each message is sent three times; the receiver shows the first copy with a correct CRC. The screen shows either the correct text or nothing.

## Commands

| Typed on the PC | What the receiver does |
|---|---|
| `Hello world` | Shows the text on the TFT screen |
| `/alarm` | Buzzer and red warning screen until a button is pressed |
| `/door 90` | Servo turns to 90° |
| `/motor 120`, `/motor -80` | DC motor runs at the target speed (encoder + PI control) |
| `/test` | Bit error rate test with a PRBS pattern |

If no valid frame arrives for 3 s, the motor stops and the servo goes back to a safe position.

## Hardware

| Part | Use |
|---|---|
| STM32 Nucleo-F446RE (on-board ST-LINK) | Transmitter; its virtual COM port is the PC link |
| EasyMx PRO v7 (STM32F107VC) | Receiver, TFT, buzzer, buttons |
| White 1 W power LED, TC4427, IRLZ34N, BC546 | LED driver with current limit (~200 mA) |
| BPW34, LM358P (5 V), LM393 | Light receiver: photodiode amplifier + comparator |
| SG90 servo | Door action |
| DC gear motor with encoder + L298N | Motor with speed control |
| Motor adapter | Supply for the L298N; the servo runs from the board's 5 V |

## Peripherals (CMSIS, register level, no HAL)

| Board | Peripheral | Use |
|---|---|---|
| Transmitter | USART2 + interrupt | Text from the PC |
| Transmitter | CRC unit | CRC-32 of each frame |
| Transmitter | TIM2 interrupt | Manchester bit timing (50 µs half-bit) |
| Transmitter | ADC1 | LED current |
| Receiver | TIM5 input capture | Edge times of the light signal |
| Receiver | ADC1 + DMA | Signal level |
| Receiver | TIM1 / TIM4 / TIM2 PWM | Buzzer / servo / DC motor |
| Receiver | TIM3 encoder mode | Motor speed |
| Receiver | USART2 + DMA | Statistics to the PC |
| Receiver | EXTI | Buttons |

## Repository structure

```
firmware/tx/     Nucleo-F446 transmitter code
firmware/rx/     EasyMx receiver code
firmware/common/ Code shared by both boards (protocol, UART, ring buffer)
hardware/        Schematics, wiring, bill of materials
docs/            Proposal, report, slides
docs/log/        Weekly development log
tools/           PC-side scripts (terminal, BER test)
```

## Plan

| Week | Goal | Status |
|---|---|---|
| 1 | LED driver and receiver circuit built; Manchester transmit works | 🟨 Both circuits work on breadboards ([report](docs/progress_report_1.md), [light tests](docs/tests/rx_plan.md)); oscilloscope measurements still open |
| 2 | Decoding and CRC on the receiver; first text from the PC on the TFT | ⬜ |
| 3 | Commands, servo, motor with PI speed control, alarm, fail-safe | ⬜ |
| 4 | Tests (bit error rate, distance, power), report, slides, demo | ⬜ |
