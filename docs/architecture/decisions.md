# Architectural decisions

Approved direction for Version 1. The investigation that led here is preserved in [repository-audit.md](repository-audit.md). Provisional notes at the end of this file are not approved requirements.

## Approved

- Microcontroller: ESP32.
- Firmware language: C++.
- Framework: Arduino.
- Build environment: PlatformIO.
- Structure: a non-blocking superloop. Modules call each other directly.
- The Node.js event bus is not carried into the firmware.
- One controller state, owned by the ESP32. The Nextion displays that state. It does not decide lighting.
- Separation of hardware drivers, services, control strategy, and HMI communication.
- Configuration persistence: ESP32 NVS.
- Display link: Nextion UART. Nextion Editor for the HMI project. Illustrator for custom graphics where needed.
- The controller runs with the display unplugged, and with no computer and no network.
- Hardware is brought up one interface at a time. Electrical checks happen in that bring-up, not for the first time at final assembly.
- Host-side tests are added when there is meaningful behaviour to test. A passing build or a passing test does not replace physical acceptance by the project owner.
- When a task identifies an established protocol, a suitable existing library is assessed before a custom protocol implementation is recommended. The assessment considers reliability, maintenance, ESP32 compatibility, bounded or non-blocking execution, diagnostics, resource use, learning value, and complexity. Using a library does not remove the need to understand the electrical interface, framing, addressing, configuration, and failure diagnosis.
- Requirements choose hardware. See [../requirements/engineering-principles.md](../requirements/engineering-principles.md).
- Git history is preserved. Generated dependencies, build outputs, and caches are not tracked.
- The retired Node.js and Next.js projects are not part of the controller and are not kept in the working tree. Git history is the record of that software. Task 000 first moved it to `archive/`; a later cleanup removed that directory. The Task 000 record still describes the move.

```mermaid
flowchart TD
  loop[loop]
  clock[Clock]
  sensor[SensorAcquisition]
  lighting[LightingControl]
  hmi[HmiLink]
  state[ControllerState]
  loop --> clock --> state
  loop --> sensor --> state
  loop --> lighting
  state --> lighting
  lighting --> pwm[PwmOutputs]
  loop --> hmi
  state --> hmi
  hmi --> nvs[NvsConfig]
```

Pin numbers are recorded after they are measured. This document assigns none.

The firmware tree (`firmware/src` split into drivers, services, control, and HMI) is the intended shape. It is created when Task 001 starts, not before.

## Provisional recommendations

These are implementation suggestions from the audit. They are not approved requirements, and they do not constrain the lighting schedule, which is still undesigned.

- Prefer Arduino core facilities already needed for an approved interface: `Wire`, `HardwareSerial`, LEDC, and `Preferences` for NVS.
- Keep unnecessary heap allocation, extra tasks, and message queues out of the control path unless a measured problem shows they are needed. `HardwareSerial` already buffers UART.
- Skip a JSON library for Nextion traffic unless a later HMI task shows a real need.
- Add a hardware-abstraction interface only to solve a concrete problem. Do not add one only so a test can mock a peripheral.
- When the control strategy exists, host tests can call a pure function of the inputs that strategy defines. Drivers are still checked on the bench.

Library choice for the RTC and the RS485 sensor waits until those tasks identify the actual protocol.
