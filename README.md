# Eden Edge Hub

Eden Edge Hub is a standalone environmental controller for a vivarium. Version 1 reads temperature and humidity and controls lighting. The ESP32 runs the controller on its own. It does not need a computer, a network, an external server, or a cloud service.

The controller is not built yet. Documents in this repository describe required behaviour and approved decisions. They do not describe firmware that already exists.

## Version 1

- Temperature and humidity from a physical RS485 sensor, including communication faults and invalid readings.
- Battery-backed timekeeping with a DS3231, so schedules run without a network.
- Lighting brightness and colour temperature, with schedules, separate sunrise and sunset durations, and manual override.
- Configuration stored in ESP32 non-volatile storage.
- A Nextion touchscreen as the only interface.

The ESP32 owns every control decision and the authoritative controller state. The controller keeps operating if the display is disconnected.

Requirements: [docs/requirements/v1-requirements.md](docs/requirements/v1-requirements.md).

## Development stack

- Microcontroller: ESP32
- Firmware: C++ on the Arduino framework
- Build: PlatformIO, edited in Cursor
- Display: Nextion, designed in Nextion Editor
- Graphics: Illustrator where a custom asset is needed
- Configuration storage: ESP32 NVS
- Sensor bus: RS485
- Display link: TTL UART
- Clock bus: I²C
- Lamp drive: PWM

There is no PlatformIO project in the tree yet. It is created in Task 001.

## Learning

This is a working piece of equipment and a way to learn the electronics, firmware, protocols, control strategy, and commissioning behind it. Each task is specified and authorised on its own. A hardware task is finished only when the physical result is confirmed, not when the code compiles.

Principles: [docs/requirements/engineering-principles.md](docs/requirements/engineering-principles.md).

## Repository

- [docs/](docs/tasks/roadmap.md) — requirements, architecture, the approved audit, the task method, and the roadmap
- [hardware/notes/](hardware/notes/inventory.md) — parts on hand and the checks still open
- [archive/](archive/README.md) — the retired Node.js demo and Next.js scaffold, kept for reference

`firmware/`, `hmi/`, wiring notes, and datasheets are added when those tasks have something to put there.

## Status

Task 000 is complete. The next task is Task 001, ESP32 bring-up on the physical board. It is not authorised yet.

Roadmap: [docs/tasks/roadmap.md](docs/tasks/roadmap.md).
