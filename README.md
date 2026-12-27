# ESP32-S3 DJ Controller

Prototype dual-deck DJ controller tested in Wokwi before moving to real hardware and USB MIDI output.

## Simulation & Demo
- Working Project: [esp32-dj-deck on Wokwi](https://wokwi.com/projects/484492062498871297)
- Status: Wiring and boot test only — USB MIDI and DJ software integration require the physical ESP32-S3 hardware.

## Bill of Materials (BOM)
| Qty | Component | Notes |
| --- | --- | --- |
| 1 | ESP32-S3 Dev Board | Native USB (for future USB MIDI) |
| 2 | Rotary Encoder (KY-040) | Deck A / Deck B jog + click switch |
| 2 | 10k Potentiometer | Crossfader + Filter/Volume |
| 3 | Touch Module (e.g. TTP223) | Simulated with 3 pushbuttons in Wokwi |
| 1 | Breadboard & Jumper Wires | Prototyping |

## Pinout (ESP32-S3)
| Control | Part Pin | ESP32-S3 Pin |
| --- | --- | --- |
| Encoder 1 (Deck A) | `CLK` / `DT` / `SW` | `4` / `5` / `6` |
| Encoder 2 (Deck B) | `CLK` / `DT` / `SW` | `7` / `15` / `16` |
| Potentiometer 1 (Crossfader) | `SIG` | `1` |
| Potentiometer 2 (Filter/Vol) | `SIG` | `2` |
| Touch 1 (Play/Pause A) | Signal | `17` |
| Touch 2 (Play/Pause B) | Signal | `18` |
| Touch 3 (Cue / Sync) | Signal | `8` |

Power: `3V3` for encoder/potentiometer VCC; `G` (GND) shared across all parts.

## Hardware Note (Wokwi vs. Real Build)
- Wokwi uses active-LOW pushbuttons (`INPUT_PULLUP`) to simulate the 3 touch modules.
- Real TTP223 touch modules typically output `HIGH` when touched, so update the pin mode and state check when flashing physical hardware.

## Repo Files
- `sketch.ino` — Firmware test sketch printing encoder, potentiometer, and button events to Serial at `115200` baud.
- `diagram.json` — Wokwi wiring layout.
<img width="746" height="651" alt="Screenshot 2026-12-27 165507" src="https://github.com/user-attachments/assets/34c7a4c0-2abb-43c1-a9f4-46d3b4afce97" />


