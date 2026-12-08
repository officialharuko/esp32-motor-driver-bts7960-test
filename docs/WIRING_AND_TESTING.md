# Wiring & Safe Bench Testing Guide

## 1. Power Rail Separation

- Power the **BTS7960 logic header (`VCC`)** from **ESP32 `3V3` or clean `5V`** (never from the raw motor battery terminal).
- Power **`B+` / `B-`** on the BTS7960 screw terminal from your `12V–24V` DC supply through a `30A` inline fuse (`F1`) and a `1000uF` bulk capacitor (`C1`).
- Tie **Logic Ground** and **Power Ground** together at a single star-ground point near the power supply negative terminal.

## 2. Bench Test Sequence

1. Disconnect the DC motor leads first and verify `FORWARD` / `REVERSE` / `STOPPED` status updates on the SH1106 OLED.
2. Measure `RPWM` (`GPIO 25`) and `LPWM` (`GPIO 26`) with a multimeter or logic analyzer to confirm only one half-bridge is active at a time.
3. Connect the DC motor under light load and verify smooth 0–255 speed ramping without ESP32 brownout resets.
