# Smart Door Lock System

An Arduino Uno-based **Smart Door Lock System** featuring a 4×4 matrix keypad, 16×2 LCD display, piezo buzzer feedback, status LED, and DC motor lock actuator.

- **Tinkercad Source**: [Smashing Krunk](https://www.tinkercad.com/things/j592HXWqNVL-smashing-krunk)
- **Controller**: Arduino Uno R3
- **Default Passcode**: `1234` (`#` to submit, `*` to clear)

## Circuit & Schematic

| Circuit View | Schematic View |
|---|---|
| ![Circuit](docs/circuit.png) | ![Schematic](docs/schematic.png) |

## Pin Mapping

| Component | Tinkercad Ref | Arduino Pin | Purpose |
|---|---|---|---|
| Keypad 4×4 (Rows 1–4) | `KEYPAD1` | `A0`, `A1`, `A2`, `A3` | Keypad row scan lines |
| Keypad 4×4 (Cols 1–4) | `KEYPAD1` | `D8`, `D9`, `D10`, `D11` | Keypad column scan lines |
| LCD 16×2 (`RS`, `ENA`) | `U3` | `D7`, `D6` | Display control signals |
| LCD 16×2 (`DB4`–`DB7`) | `U3` | `D5`, `D4`, `D3`, `D2` | 4-bit display data bus |
| DC Motor (Lock Actuator) | `M1` | `D13` | Activates for 3 s when access is granted |
| Red LED + 1 kΩ Resistor | `D1`, `R1` | `A4` | Blinks on wrong password |
| Piezo Buzzer | `PIEZO1` | `A5` | Key press, unlock chime, and error alarm |
| 250 kΩ Potentiometer | `Rpot1` | `U3 VO` | LCD contrast adjustment |

## Bill of Materials

See [hardware/bom.csv](hardware/bom.csv):
- 1 × Arduino Uno R3 (`U1`)
- 1 × Breadboard
- 1 × 4×4 Keypad (`KEYPAD1`)
- 1 × 16×2 LCD (`U3`)
- 1 × 250 kΩ Potentiometer (`Rpot1`)
- 1 × DC Motor (`M1`)
- 1 × Piezo Buzzer (`PIEZO1`)
- 1 × Red LED (`D1`) + 1 × 1 kΩ Resistor (`R1`)

## Fixes Applied from Original Tinkercad Export

The original exported sketch ([original/smashing_krunk.ino](original/smashing_krunk.ino)) conflicted with almost every component in the circuit:
1. **Corrected Keypad Pins**: Changed `rowPins` from `{9, 8, 7, 6}` and `colPins` from `{5, 4, 3, 2}` (which collided with the LCD wiring) to `{A0, A1, A2, A3}` and `{8, 9, 10, 11}`.
2. **Replaced Missing Servo with DC Motor Actuator**: Removed unused `<Servo.h>` on `D10` and wired lock actuation to `M1` on `D13`.
3. **Integrated LCD, Buzzer & Red LED**: Added `<LiquidCrystal.h>` on `(7, 6, 5, 4, 3, 2)` for masked PIN entry and status messages, plus audio/LED feedback on `A5` and `A4` and an input length guard (`MAX_INPUT_LEN = 12`).

> **Important Circuit Fix Required in Tinkercad / Hardware**:
> 1. In the Tinkercad circuit, Arduino `5V` is not wired to the breadboard `+` rail—add a jumper from Arduino `5V` to the breadboard `+` rail so `U3` (LCD 16×2) and `Rpot1` receive power.
> 2. In physical hardware, drive DC Motor `M1` via an NPN transistor (e.g., 2N2222) with a flyback diode (1N4007) instead of directly from `D13`, and add a `220 Ω` resistor on LCD `LED+`.
