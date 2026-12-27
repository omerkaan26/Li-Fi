# Light tests

We sent text with the LED and received it with the photodiode. All tests were done on 27 December 2026.

<img src="light_test_setup.jpg" width="600" alt="Transmitter and receiver on two breadboards">

*Left: transmitter with the LED. Right: receiver circuit. The photodiode is between the red and black clips. The Nucleo and the logic analyser are at the top.*

## How we tested

1. The PC sends a word to the Nucleo.
2. The LED sends the word as light.
3. The photodiode and the receiver circuit turn the light back into a signal.
4. The logic analyser records the signal, and a Python script on the PC reads the word.

The EasyMx board is not used yet. It will read the word in the next step.

The LED sends every message three times. We counted every copy.

## Test 1: distance

We sent `hello` with the room light on.

| Distance | Correct messages | File |
|---|---|---|
| 10 cm | 65 of 65 | [d10](d10.sr) |
| 20 cm | 66 of 66 | [d20](d20.sr) |
| 30 cm | 66 of 66 | [d30](d30.sr) |
| 40 cm | 66 of 66 | [d40](d40.sr) |
| 50 cm | 64 of 64 | [d50](d50.sr) |

All 327 messages were correct. The signal was cleanest from 20 to 50 cm.

## Test 2: is it really the light?

We wanted to be sure that the signal does not come through the wires. We sent random words and only covered the photodiode.

| Photodiode | Correct messages | File |
|---|---|---|
| Covered | 0 of 59 | [L6_covered](L6_covered.sr) |
| Open | 57 of 57 | [L6_open](L6_open.sr) |

The words were the same as the words we sent. So the text really goes through the light.

## Test 3: a long sentence

We sent a sentence with 15 words again and again for 25 seconds:

> merhaba bizim projemiz metinleri sadece beyaz bir LED ile on santimden elli santime kadar yolluyor

One message can have at most 32 characters, so we sent the sentence in 4 parts.

| What we counted | Correct |
|---|---|
| Whole sentences | 36 of 36 |
| Messages (every copy) | 435 of 435 |

No letter was wrong. File: [long_text](long_text.sr)

## Problems we saw

- When the LED was too close, there was too much light and the signal was bad. Moving the LED away fixed it.
- With the photodiode covered, some small pulses were still there. They come from the wires. They did not carry any message.

## Still to do

- Read the messages on the EasyMx board.
- Test with a strong lamp near the photodiode.

## Other files

- [L1_light_0x00](L1_light_0x00.sr): test signal through light
- [L2_light_hello](L2_light_hello.sr): the first `hello`, 12 of 12 correct
- [L1_blocked](L1_blocked.sr): hand in front of the photodiode, 0 of 12
- [L1_covered](L1_covered.sr): photodiode covered, 0 of 12

To read a file: `python tools/sr_decode.py docs/tests/d30.sr --light`
