# ESP32 BTS7960 Motor Driver & OLED Bench Test

Hardware bench-test firmware, **EasyEDA Standard Edition schematic**, SVG diagram, and LCSC BOM for testing a **BTS7960 43A H-Bridge Motor Driver** with live direction/duty telemetry on a **128x64 SH1106 I2C OLED**.

## Schematic Preview & Explanation

![BTS7960 & ESP32 EasyEDA Schematic](./schematics/bts7960_esp32_schematic.svg)

- **ESP32 Controller (`U1`)**: Drives `RPWM` (`GPIO 25`) and `LPWM` (`GPIO 26`) at 5 kHz PWM, enables half-bridges on `GPIO 18`/`19`, and drives the `SH1106` OLED over I2C (`GPIO 21`/`22`).
- **Power & Protection (`F1`, `C1`)**: Protects the `12V–24V` motor rail with a `30A` ATO fuse and `1000uF` bulk capacitor while keeping logic ground star-tied to power ground.

## Tech Stack & Hardware

| Component | Purpose |
| --- | --- |
| **ESP32 DevKit** | 5 kHz 8-bit LEDC PWM generation & I2C master |
| **BTS7960 Module** | High-current DC motor H-bridge (`RPWM`, `LPWM`, `R_EN`, `L_EN`) |
| **SH1106 OLED (0x3C)** | Real-time status (`FORWARD`, `REVERSE`, `STOPPED`) and PWM duty readout |
| **EasyEDA Source JSON** | Ready-to-open schematic file in EasyEDA Standard / Pro |

## Wiring Pinout

| ESP32 Pin | Target Module | Signal | Notes |
| --- | --- | --- | --- |
| `GPIO 25` | BTS7960 `RPWM` | Forward PWM | 5 kHz, 8-bit (`0–255`) |
| `GPIO 26` | BTS7960 `LPWM` | Reverse PWM | 5 kHz, 8-bit (`0–255`) |
| `GPIO 18` | BTS7960 `R_EN` | Forward Enable | Driven `HIGH` in `setup()` |
| `GPIO 19` | BTS7960 `L_EN` | Reverse Enable | Driven `HIGH` in `setup()` |
| `GPIO 21` | SH1106 `SDA` | I2C Data | `3.3V` logic |
| `GPIO 22` | SH1106 `SCL` | I2C Clock | `3.3V` logic |
| `3V3` / `GND` | BTS7960 `VCC` / `GND` & OLED | Logic Power | Keep common reference ground |

## Opening the EasyEDA Schematic

1. Open [EasyEDA Editor](https://easyeda.com/editor).
2. Click **File -> Open -> EasyEDA Source...**
3. Load [schematics/bts7960_esp32_easyeda.json](./schematics/bts7960_esp32_easyeda.json) and click **Apply**.
4. View the rendered diagram directly in [schematics/bts7960_esp32_schematic.svg](./schematics/bts7960_esp32_schematic.svg).

## Libraries Required (Arduino IDE)

- `Adafruit GFX Library`
- `Adafruit SH110X`
- `ESP32 Arduino Core v3.x` (`ledcAttach` / `ledcWrite`)

## Documentation

See [docs/WIRING_AND_TESTING.md](./docs/WIRING_AND_TESTING.md) for power-rail isolation, star grounding, and safe bench-test steps.
