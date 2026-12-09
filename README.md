# Li-Fi: Sending Text and Commands with Visible Light

Embedded Systems term project – Abdullah Gül University, Electrical-Electronics Engineering

**Team:** Ömer Kaan Avşar, Barış Daşdemir

## What it does

A user types a message on a PC. The transmitter (STM32F103 "Blue Pill") sends it by switching an LED on and off very fast. The receiver (EasyMx PRO v7, STM32F107) reads the light with a photodiode, decodes the message and shows it on its TFT screen. If the message is a command, the receiver also controls a buzzer, a servo motor or a DC motor.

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
| STM32F103C8 Blue Pill + ST-Link | Transmitter |
| EasyMx PRO v7 (STM32F107VC) | Receiver, TFT, buzzer, buttons |
| Arduino Nano (USB-UART bridge) | PC → transmitter |
| White power LED, TC4427, IRLZ44N, BC547 | LED driver with current limit (~200 mA) |
| BPW34, MCP602, LM393 | Light receiver: photodiode amplifier + comparator |
| SG90 servo | Door action |
| DC gear motor with encoder + TB6612FNG | Motor with speed control |
| 5 V / 2 A adapter | Supply for servo and motor |

## Peripherals (CMSIS, register level, no HAL)

| Board | Peripheral | Use |
|---|---|---|
| Transmitter | USART1 + interrupt | Text from the PC |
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
firmware/tx/     Blue Pill transmitter code
firmware/rx/     EasyMx receiver code
hardware/        Schematics, wiring, bill of materials
docs/            Proposal, report, slides
docs/log/        Weekly development log
tools/           PC-side scripts (terminal, BER test)
```

## Plan

| Week | Goal | Status |
|---|---|---|
| 1 | LED driver and receiver circuit built; Manchester transmit works | ⬜ |
| 2 | Decoding and CRC on the receiver; first text from the PC on the TFT | ⬜ |
| 3 | Commands, servo, motor with PI speed control, alarm, fail-safe | ⬜ |
| 4 | Tests (bit error rate, distance, power), report, slides, demo | ⬜ |
