# Status of this document

This file preserves the revised repository audit as the approved baseline for Eden Edge Hub. The audit text below is unchanged from the version the project owner approved.

Two sentences in that text say Task 000 is not yet authorised, and that repository changes must wait. Those sentences describe the audit at approval time. Task 000 was authorised afterwards. Its record is [../tasks/000-repository-preparation.md](../tasks/000-repository-preparation.md).

Paths such as `edge-hub/` and `dashboard/` are the locations at audit time. Task 000 moved those trees to `archive/edge-hub/` and `archive/dashboard/` without editing their contents. A later cleanup removed `archive/` from the working tree because Git history already preserves that software. The sentence above is unchanged as a record of what Task 000 did.

Working documents derived from this audit:

- [Engineering principles](../requirements/engineering-principles.md)
- [Version 1 requirements](../requirements/v1-requirements.md)
- [Architectural decisions](decisions.md)
- [Unresolved design decisions](unresolved-decisions.md)
- [Roadmap](../tasks/roadmap.md)
- [Hardware inventory](../../hardware/notes/inventory.md)

Later tasks update those working documents. They do not silently rewrite this audit. Items marked provisional in the audit are not approved requirements. Items marked unresolved stay open until their own task.

---
# Eden Edge Hub — Revised Repository Audit

This revision incorporates the owner review of the original audit. Repository findings are unchanged. Several earlier recommendations are withdrawn because they conflict with the approved principles below.

This document does not authorise repository changes, firmware, PlatformIO setup, pin assignment, restructuring, commits, or hardware purchases. Task 000 is described here and will be authorised separately.

Confirmed findings come from the files and git history on `main` at `53699ef` (`origin/main`, https://github.com/Lee-jr-81/eden-project.git). The working tree was clean at the time of the audit.

## How to read this report

Each statement below is one of the following:

- **Principle.** An approved rule for how decisions are made.
- **Requirement.** Approved Version 1 functionality. It stays even if current parts cannot provide it.
- **Decision.** An approved architectural or process choice.
- **Finding.** Something confirmed in the repository.
- **Provisional.** An implementation idea for a later task. It is not a requirement.
- **Unresolved.** A design choice that must be made deliberately before the related code is written.
- **Hardware question.** Compatibility that still needs documentation and measurement.

## 1. Fundamental engineering principles

These principles are approved.

### 1.1 Requirements-driven hardware selection

Functional requirements dictate hardware selection. Parts already on hand are for learning and first experiments. They do not define the finished controller.

If a part is unsuitable, incompatible, unreliable, or insufficient, an alternative is identified and proposed for approval. Requirements are not removed or reduced to suit the part. Any change to a functional requirement needs explicit approval from the project owner.

Selection criteria, when a replacement is actually proposed: functional suitability, electrical compatibility, reliability, engineering quality, cost, maintainability, and fitness for the vivarium environment.

Existing equipment is evaluated before a replacement is proposed. Availability of a part does not override the specification. A replacement is not recommended until that assessment is done, unless reliable documentation already shows a conclusive incompatibility.

### 1.2 Decision ownership

The project owner owns functional requirements, product design, and significant architectural decisions.

The coding agent may identify limits, recommend alternatives, and propose improvements. The agent does not, on its own:

- Remove or reduce a functional requirement.
- Introduce operating behaviour that has not been approved.
- Expand project scope.
- Treat an unresolved design choice as if it were already approved.

Recommendations stay labelled as recommendations until the owner approves them.

### 1.3 Practical engineering and learning

Eden is a working controller and a learning platform. The owner should come to understand the electronics, firmware, protocols, and control strategies being used. Speed of producing software is not the only goal. Work proceeds in small tasks aligned with the hardware being learned. Large amounts of functionality are not written ahead of that verification.

## 2. Executive summary

**Finding.** Eden is still a desktop sketch. The only running behaviour is a Node process that invents a temperature and humidity every 10 seconds and prints them. Lighting control, timekeeping, storage, RS485, PWM, and a physical HMI are not in the repository.

**Decision.** The salvage assessment in section 6 is approved. The TypeScript and Node.js architecture is not ported into firmware. Legacy software may be archived for reference. Git history is preserved.

**Decision.** V1 firmware is C++ on an ESP32, built with PlatformIO and the Arduino framework, as a non-blocking superloop. The ESP32 holds the only authoritative controller state. The Nextion is the only HMI. The controller keeps running if the display is absent. Configuration is stored in ESP32 NVS. There is no network, web app, external database, or cloud service in V1.

**Requirement.** Colour temperature control remains part of V1. If the current LED strip or HW-548 modules cannot provide it safely, replacement hardware is proposed after assessment. The requirement is not dropped.

**Unresolved.** The lighting schedule representation, setpoint count, interpolation method, manual-override persistence, restart behaviour, invalid-RTC behaviour, default outputs, and fault recovery are not decided in this report. They are designed in Task 006 before that behaviour is implemented.

**Hardware question.** No pin map, sensor manual, wiring note, or datasheet is in the repo. Compatibility is unverified.

## 3. Approved functional requirements

These are approved. They are not reduced to match parts on hand.

### Environmental monitoring

- Genuine temperature and humidity from the physical RS485 sensor.
- Current readings held by the controller.
- Communication failures detected.
- Invalid or unavailable readings detected.
- Readings and communication status shown on the local HMI.
- No historical telemetry storage.

### Lighting

- PWM brightness control.
- Colour temperature control through warm and cool white channels.
- Manual lighting control.
- Configurable lighting schedules.
- Sunrise transitions and sunset transitions, with independently configurable durations.
- Manual overrides of scheduled operation.
- Predictable lighting behaviour after restart. What "predictable" means in each fault and power-loss case is unresolved (section 8) and will be specified before implementation.

### Timekeeping

- Date and time from the DS3231, including through power loss via its battery backup.
- Schedules run without a network.
- Date and time can be set from the local HMI.
- Invalid or unavailable RTC data is detected.

### Configuration persistence

- Relevant configuration stored in ESP32 non-volatile storage.
- Configuration survives restart and power loss.
- What is stored, and what happens if stored data is missing or corrupt, is specified in Task 006. It may include schedules, brightness, colour temperature, separate sunrise and sunset durations, and operating preferences.

### Physical HMI

- The Nextion is the only V1 HMI, built in Nextion Editor, with custom Illustrator assets where needed.
- It shows readings, date and time, lighting status, and diagnostics, and it provides controls for brightness, colour temperature, schedules, sunrise, sunset, manual and automatic modes, and settings.
- The display handles presentation and input. The ESP32 validates changes, stores configuration, and owns controller state.
- The controller continues to operate if the HMI is disconnected.

### Explicitly outside V1

React dashboards, browser HMIs, web application work, Node.js as a runtime dependency of the controller, remote monitoring, networking infrastructure, external servers, Supabase, external databases, historical telemetry, trend graphs, cloud services, MQTT, 230 V grow-light control, and misting-pump control.

Future versions may consider network features separately. V1 does not gain infrastructure for them in advance.

## 4. Approved architectural decisions

- ESP32 firmware in C++ with PlatformIO and the Arduino framework.
- A non-blocking superloop, with direct calls between modules.
- The existing Node event bus is not carried into firmware.
- One authoritative controller state, owned by the ESP32.
- Separation of hardware drivers, control strategies, configuration, and HMI communication.
- Nextion as the sole V1 HMI. Nextion Editor for the HMI project. Illustrator for custom graphics where appropriate.
- The controller operates without the HMI, without a computer, and without a network.
- Configuration persistence uses ESP32 NVS.
- Hardware is brought up one interface at a time, with electrical checks during that bring-up and physical acceptance by the project owner.
- Git history is preserved. Legacy software is archived, not deleted from history.
- Generated dependencies, build outputs, and caches are excluded from Git tracking.
- Established protocols are implemented with a suitable existing library when one meets the criteria in section 10, after the owner can still explain the protocol. Custom protocol stacks are not the default.
- Host-side automated tests are added when meaningful, testable behaviour exists. They do not replace bench verification.
- The repository layout in section 11 is the intended shape as the project grows. Directories are created when they are useful. Empty placeholder files are not added for their own sake.
- Repository restructuring is Task 000 and is authorised separately.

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

Module responsibilities that follow from the approved split:

- **Drivers.** Thin wrappers for RS485 and the transceiver direction pin, DS3231 over I²C, PWM, Nextion UART, NVS, and GPIO. Pin numbers are written into one board header only after they are measured. This report assigns no pins.
- **Sensor acquisition.** Obtain a reading, detect timeout and invalid data, and update controller state. Framing and parsing follow the protocol identified for the actual sensor.
- **Clock.** Read the DS3231 and expose whether the time is valid. Schedules use this clock.
- **Lighting control.** Apply the strategy specified in Task 006. The display does not compute duties.
- **Controller state.** The single struct the HMI copies: readings and sensor fault, time and clock fault, operating mode, outputs, and configuration status. Exact fields are settled with the strategy.
- **Configuration.** Load, validate, and save the configuration the strategy defines.
- **HMI link.** Map state to the display and map user input to validated changes.
- **Diagnostics.** Faults live in controller state and are available on the serial port during development and on the HMI.

**Provisional.** Keep the control path free of unnecessary heap allocation, extra tasks, and message queues. `HardwareSerial` already buffers UART. Extra FreeRTOS tasks are considered only if a measured timing problem appears. This is guidance for simplicity, not a cap on the future schedule model.

**Withdrawn from the previous audit.** A daily list of at most eight setpoints. One shared ramp duration for sunrise and sunset. Persisting manual mode across power loss. Forcing outputs off when the RTC is invalid. Dropping colour temperature if the current strip has a single channel. Deferring all host tests until the strategy task. Leaving supply, ground, and logic-level checks until final assembly.

## 5. Repository implementation status

### Git

**Finding.**

- Branch `main`, even with `origin/main`. No uncommitted changes at audit time.
- `52ce767` (2026-06-24) — initial commit, [README.md](README.md) only: "An environment controller for my vivarium and house plants".
- `3a4b174` (2026-07-02) — "Started on the event driven code". Added the Next.js scaffold, the edge-hub sources, and committed `node_modules` for the repo root and `edge-hub`.
- `53699ef` (2026-07-02) — "got the first vertical slice working". Filled in [edge-hub/src/index.ts](edge-hub/src/index.ts), [edge-hub/src/scheduler.ts](edge-hub/src/scheduler.ts), and [edge-hub/src/logger.ts](edge-hub/src/logger.ts).
- About 1,201 tracked paths. About 1,164 are `node_modules`, including Windows binaries and the Vitest cache. [dashboard/.gitignore](dashboard/.gitignore) ignores `dashboard/node_modules` (present on disk, not tracked). There is no root or `edge-hub` `.gitignore`.
- No `.github` workflow, no firmware, no `docs/` directory.

### What actually runs

**Finding.** [edge-hub/src/index.ts](edge-hub/src/index.ts) starts a logger and a scheduler. Every 10 seconds [edge-hub/src/scheduler.ts](edge-hub/src/scheduler.ts) calls [edge-hub/src/sensors.ts](edge-hub/src/sensors.ts), wraps the result in [edge-hub/src/eventFactory.ts](edge-hub/src/eventFactory.ts), and emits it on [edge-hub/src/eventBus.ts](edge-hub/src/eventBus.ts). The logger prints to the console.

The sensor function is a random number generator:

```6:18:edge-hub/src/sensors.ts
//TODO: Replace simulated values with RS485 sensor readings.
export function readSensor(): SensorReading {
    const temperature = 31 + Math.random() * 2;
    const humidity = 25 + Math.random() * 75;
    const id = "sensor-001"
    const timestamp = new Date();
    // ...
}
```

That path was not executed again during the audit. The commit message says the slice worked. Static reading shows the console path is complete.

### Comment-only files

**Finding.** These files are not imported by `index.ts` and contain no code:

- [edge-hub/src/mqtt.ts](edge-hub/src/mqtt.ts) — a comment describing publish and subscribe.
- [edge-hub/src/database.ts](edge-hub/src/database.ts) — a comment describing Supabase save and retrieve.
- [edge-hub/src/config.ts](edge-hub/src/config.ts) — one comment listing intervals, MQTT addresses, and database URLs.

Those comments describe intended work. They are not implementation.

### Dashboard

**Finding.** [dashboard/app/page.tsx](dashboard/app/page.tsx) renders the heading "Eden Dashboard". [dashboard/app/layout.tsx](dashboard/app/layout.tsx) still has the create-next-app title "Create Next App". [dashboard/app/globals.css](dashboard/app/globals.css) is a small CSS reset. Tailwind and ESLint are configured in [dashboard/package.json](dashboard/package.json) and are unused by the page. Public SVGs are the Next.js template icons. The dashboard does not talk to edge-hub.

### Tests

**Finding.** Two test files exist:

- [edge-hub/src/sensors.test.ts](edge-hub/src/sensors.test.ts) checks that a reading has `id`, `temperature`, `humidity`, and `timestamp`, and that the random values fall in the simulator ranges (temperature 31–33, humidity 25–100). It does not require `id === "sensor-001"`.
- [edge-hub/src/eventFactory.test.ts](edge-hub/src/eventFactory.test.ts) checks that the factory copies the reading and sets `eventName` to `SensorReadingCreated`.

The committed Vitest cache records those two files as not failed. The same commit added a cache entry for `src/scheduler.test.ts` with `failed: true` and `duration: 0`. That file is not in any commit. Scheduler, logger, event bus, and `index.ts` have no tests. The cache is not a current test report. These tests do not describe V1 behaviour.

### Unused tooling

**Finding.** [edge-hub/package.json](edge-hub/package.json) depends on `esbuild` and `undici-types`. No source file imports them. Scripts are `tsx` for dev, `tsc` for build, and `vitest` for test. [edge-hub/tsconfig.json](edge-hub/tsconfig.json) sets `jsx: react-jsx` and leaves `outDir` commented out. The root [package.json](package.json) only declares `@types/node`.

### Status labels

- Functional on a PC, as a console demo: simulated reading, event wrap, console log.
- Incomplete relative to comments in the scheduler's neighbours: nothing is stored or published.
- Experimental: the event-bus shape, with two planned subscribers left empty.
- Described only in comments: MQTT, Supabase, configuration.
- Absent from the repo: firmware, HMI project, schedules, PWM, RTC, NVS, fault handling, hardware notes.

## 6. Existing architecture and salvage

**Finding.** The Node path is a 10-second poll, a simulated reading, an event envelope, and a console subscriber.

```mermaid
flowchart LR
  tick[setInterval_10s]
  sensor[readSensor]
  factory[createSensorReadingEvent]
  bus[Node_EventEmitter]
  logger[console_logger]
  tick --> sensor --> factory --> bus --> logger
```

The Node `EventEmitter` was a reasonable seam when MQTT and a database were expected subscribers. One subscriber was written. The scheduler file is a poll timer. It contains no lighting schedule. Both timestamps come from `new Date()` on the PC. A failed read cannot be represented. `SensorReading.id` is the constant `"sensor-001"`.

**Decision.** That event bus is not used in the ESP32 firmware. V1 is one controller, one sensor, one display, and a defined lighting output. Direct calls keep the order of work visible.

The salvage classifications below are approved.

### Scheduler — Retire the code; port only the poll interval

[edge-hub/src/scheduler.ts](edge-hub/src/scheduler.ts) is `setInterval` at 10 seconds around the simulator and the event factory. Lighting schedules are a new design in Task 006. There is no schedule algorithm here to port. Firmware will poll the sensor on a timed interval. That interval is the only idea carried forward.

### Event bus — Retire

[edge-hub/src/eventBus.ts](edge-hub/src/eventBus.ts) is `new EventEmitter()`. Call the next function directly.

### Event factory — Retire

[edge-hub/src/eventFactory.ts](edge-hub/src/eventFactory.ts) copies a reading into `{ eventName, payload, timestamp }`. No rule to reimplement.

### Sensor reading model — Port the data, retire the type

[edge-hub/src/types.ts](edge-hub/src/types.ts) `SensorReading` is `id`, `timestamp`, `temperature`, `humidity`. The environmental pair is ported into a C++ struct that also carries communication status (ok, timeout, invalid). The string id waits until a second sensor exists. A timestamp, when needed, comes from the RTC and is for freshness and diagnostics. V1 does not store history.

### Sensor simulation — Retire

[edge-hub/src/sensors.ts](edge-hub/src/sensors.ts) stays out of the firmware. The random ranges are not a sensor specification.

### Configuration management — Retire the file

[edge-hub/src/config.ts](edge-hub/src/config.ts) has no values. V1 persistence is new NVS work, specified with the control strategy.

### Logging — Retire the module

[edge-hub/src/logger.ts](edge-hub/src/logger.ts) subscribes to one event and prints it. Bring-up uses `Serial` at the call site. A logging framework is unnecessary.

### TypeScript interfaces and domain models — Retire

The only domain types are `SensorReading` and `SensorReadingCreated`. Mode, override, schedule, ramp, fault, and configuration types are written for the controller when those decisions are made. They are not translated from these two interfaces.

### Automated tests — Retire the cases; keep the test style

The two Vitest files specify the simulator and the event envelope. The GIVEN / WHEN / THEN style is kept. New tests target real behaviour as it appears (section 9). The phantom `scheduler.test.ts` cache entry is ignored.

### Frontend — Archive

The dashboard is a create-next-app shell plus a heading. No component or data flow is reusable. It leaves the active tree during Task 000 and remains in git history. It is outside the V1 roadmap.

### Backend — Retire

There is no server. The edge-hub process, the MQTT stub, and the Supabase stub are outside V1. Nothing there is ported.

### Documentation — Retire the boilerplate; write notes as decisions and measurements are made

[README.md](README.md) is the one-line project intent and can seed a new readme during Task 000. [dashboard/README.md](dashboard/README.md) is the Next.js starter text. Source comments overstate MQTT, the database, and configuration. Approved requirements, decisions, and unresolved items move into `docs/` when Task 000 is done. Pin numbers are written only after they are observed.

### Development tooling — Retire for V1

TypeScript, tsx, Vitest, Next.js, ESLint, and Tailwind belong to the retired stack. PlatformIO with the Arduino-ESP32 core replaces them. Task 000 adds a root `.gitignore` for `.pio/`, `node_modules/`, and local editor files, and stops tracking `node_modules` in a normal commit. History is not rewritten to purge old blobs.

### Index and package manifests — Retire

[edge-hub/src/index.ts](edge-hub/src/index.ts) only wires the demo. The package manifests document a Node app.

## 7. Firmware architecture notes that remain provisional

These are implementation suggestions for later tasks. They are not approved requirements.

- Prefer the Arduino core facilities already needed: `Wire`, `HardwareSerial`, LEDC, and `Preferences` for NVS.
- When Task 002 or Task 003 identifies a real protocol, choose a library using section 10 before writing a parser from scratch.
- Skip a JSON library for Nextion traffic unless a later HMI task shows a real need. Short fixed commands are enough for a first link.
- Add a hardware-abstraction interface only where it removes a concrete problem. Do not add interfaces solely so a test can mock a peripheral.
- The test seam for lighting math is a pure function of the inputs Task 006 defines. Driver code is checked on the bench.

## 8. Unresolved design decisions

These are recorded on purpose. They are not approved behaviour. Task 006 specifies them, with the owner's approval, before the corresponding firmware is written. Safe, predictable behaviour is defined before it is coded.

- Schedule representation: how a configurable lighting schedule is stored and evaluated. Setpoint count and interpolation stay open. No arbitrary limit is adopted in advance.
- Sunrise duration and sunset duration are independently configurable. How a transition is computed is open.
- Whether a manual override or manual mode survives a power interruption.
- How the controller returns to automatic operation.
- Lighting behaviour immediately after restart, including restart in the middle of a transition.
- Behaviour when RTC data is invalid or the RTC is unavailable.
- Default output states when no valid configuration or no valid time is available.
- Recovery after sensor, RTC, or HMI communication faults, including whether the last good output is held.
- Behaviour when stored configuration is missing or corrupt.

**Requirement that still applies while those are open.** Restart behaviour must be predictable once it is specified. The specification comes before implementation.

## 9. Automated testing

**Decision.** Host-side tests are introduced with the behaviour they cover, not postponed until Task 006 and not invented where there is nothing meaningful to test.

Useful targets as the code appears:

- Protocol response parsing.
- Sensor data validation.
- Communication timeout handling.
- RTC data validation.
- Configuration validation.
- Lighting calculations.
- Schedule execution.
- HMI command parsing.
- Controller state transitions.

**Decision.** Tests support confidence. They do not justify extra abstractions. A green build and a green test run do not complete a hardware-dependent task. The project owner confirms physical acceptance.

**Finding.** The existing Vitest cases are retired with the simulator (section 6). They are not the start of the new suite.

**Provisional for Task 001.** Serial output and a GPIO toggle have little pure logic. That task is accepted on the bench. A host test is added only if the bring-up code grows a real rule worth locking in.

## 10. Communication protocol libraries

**Decision.** When a bring-up task identifies an established protocol, a suitable existing library is assessed before a custom implementation is recommended.

If the environmental sensor is Modbus RTU, a maintained Modbus library is a candidate. The same approach applies to other identified protocols, including the DS3231 register interface if a small library is clearer than hand-rolled register reads.

Assessment criteria:

- Reliability and maintenance.
- ESP32 compatibility.
- Non-blocking behaviour, or execution time that stays bounded inside `loop()`.
- Diagnostics.
- Resource use.
- How much it helps or hinders learning.
- Implementation complexity compared with a short, well-understood driver.

**Decision.** The owner still learns the electrical interface, framing, addressing, configuration, and how to diagnose a failure. A library does not replace that understanding. Reimplementing a standard protocol is not the default.

**Hardware question.** The sensor protocol is not identified in the repository. No library is selected in this report.

## 11. Repository organisation

**Decision.** The intended layout, created as it becomes useful:

```text
eden-project/
├── firmware/
│   ├── platformio.ini
│   ├── src/
│   │   ├── main.cpp
│   │   ├── drivers/
│   │   ├── services/
│   │   ├── control/
│   │   └── hmi/
│   └── test/
├── hmi/
│   ├── nextion/
│   └── assets/
├── hardware/
│   ├── notes/
│   ├── wiring/
│   └── datasheets/
├── docs/
│   ├── requirements/
│   ├── architecture/
│   └── tasks/
├── archive/
│   ├── edge-hub/
│   └── dashboard/
├── README.md
└── .gitignore
```

`docs/` holds project requirements, approved architectural decisions, unresolved design decisions, task specifications, and the roadmap.

`hardware/` holds equipment notes, datasheets or references the project may store, measured results, verified pin assignments, wiring, compatibility assessments, and commissioning records. Datasheet files are stored only when redistribution is allowed; otherwise the note holds a reference and the measurements.

`firmware/` begins as the Task 001 sketch and grows. A bring-up program can sit beside the controller until that interface is accepted, then the driver moves under `src/drivers/`. One board header records measured pins.

Legacy projects move to `archive/` with `git mv` during Task 000. History is not rewritten. Tracked `node_modules` leaves the index in a normal commit. `firmware/` is created in Task 001, not as an empty tree in Task 000, unless Task 000's own specification says otherwise when it is authorised.

## 12. Hardware questions and electrical safety

**Decision.** Electrical compatibility is established in the bring-up task for that interface. Task 008 records arrangements that were already validated. It is not the first time voltages, grounds, and limits are checked.

Every hardware task checks what applies to that circuit:

- Supply voltage.
- Logic-level compatibility.
- Common ground and signal reference.
- GPIO voltage and current limits.
- Power-supply capacity.
- Polarity.
- Switching behaviour where a MOSFET or similar device is involved.
- Protection appropriate to the experiment.
- Interaction between USB power and an external supply.
- Temperature where a part can overheat.

Specifications are checked against manufacturer documentation and against measurement. A generic product title is not evidence of compatibility. Protecting the ESP32 during experiments is part of the task. Interfaces are proven alone before they are combined.

**Hardware questions.** None of the following are answered by the repository. No replacement part is proposed here.

- **ESP32 identity.** Which ELEGOO board, which USB-UART chip, flash size, and which pins are safe. Settled by inspection and by Task 001.
- **Pin map.** I²C, UART, RS485 direction, and PWM pins are chosen on the bench and recorded after measurement.
- **RS485 sensor.** Protocol, baud, parity, address, registers, supply voltage, A/B polarity, and termination. The parser waits on the manual or a captured known-good frame. Transceiver DE/RE polarity is confirmed on the 3.3 V module in hand.
- **Nextion levels.** TX and RX voltages relative to ESP32 pin limits, measured before the UART is connected. If the levels are unsafe, the wires stay off and the measurement is the result of that step. A level shifter or divider is proposed only from that measurement.
- **LED strip.** Channel count, common anode or cathode, voltage, and current at the required brightness and colour temperature. Assessment of the strip in hand comes before any proposal to replace it. Colour temperature remains required either way.
- **HW-548.** Whether 3.3 V PWM turns it fully on, high-side or low-side, current rating versus the strip, and a PWM frequency at which it switches cleanly. Confirmed with documentation and a meter before the strip is connected.
- **Power path.** HDR-60-24 is 24 V. The strip is described as 5 V, fed through a 24 V-to-5 V converter whose current rating is unknown. Converter capacity is compared with measured strip current. The ESP32 USB and external 5 V paths are checked against the board documentation before they are used together.
- **DS3231.** Module supply range, I²C address, pull-ups, and the battery charge circuit. The cell type is confirmed before a battery is left installed. Some clone boards trickle-charge a primary cell.
- **Grounds.** 24 V, 5 V, RS485, and Nextion need a defined common reference, decided and checked when those circuits are first wired, then documented again at assembly.

## 13. Development roadmap

**Decision.** The sequence below is provisional. Tasks may be split or reordered when hardware availability or a real dependency requires it. A later task that depends on an interface waits until that interface has physical acceptance from the project owner. Firmware is not written far ahead of the hardware stage that can verify it.

Each authorised task is written up in `docs/tasks/` with, where they apply: objective, scope, technical requirements, boundaries, dependencies, hardware, risks, acceptance criteria, automated tests, physical tests, and documentation. The notes below are the roadmap, not those full specifications.

### Task 000 — Repository preparation

- **Objective.** Archive the legacy Node and Next.js projects, stop tracking generated dependencies, and establish `docs/` with the approved requirements, decisions, unresolved items, and this roadmap.
- **Depends on.** Approval of this revised audit, then a separate authorisation to perform the task.
- **Boundaries.** No firmware, no PlatformIO project, no pin assignments, no HMI screens.
- **Acceptance.** `edge-hub` and `dashboard` live under `archive/` via `git mv`. `node_modules` is no longer tracked. `.gitignore` covers dependencies and build outputs. History still contains the old commits. `docs/` states requirements, approved decisions, and the unresolved list in section 8. The owner can see which choices are still open.

### Task 001 — ESP32 bring-up

- **Objective.** Compile, upload, and observe this ELEGOO board.
- **Hardware.** ESP32 and USB cable. Confirm USB power is the only supply on the board during this task.
- **Software.** A new `firmware/` PlatformIO project. Serial identity and heartbeat. One GPIO toggled.
- **Depends on.** Task 000, unless the owner authorises a different order.
- **Risks.** Wrong board definition, USB driver, wrong port.
- **Tests.** Physical acceptance is the criterion. Add a host test only if real logic appears.
- **Acceptance.** The owner sees a successful upload, serial text with chip identity, and a confirmed GPIO toggle. The note records the board marking, USB chip, port, and the pin that was actually used.

### Task 002 — Real-time clock

- **Objective.** Read and set the DS3231, and keep time across a short power cut on battery.
- **Hardware.** DS3231 module. Electrical checks first: supply voltage, pull-ups, address, battery circuit.
- **Depends on.** Task 001 notes. A library is assessed if it is the clearer way to talk to a chip whose registers are already understood.
- **Risks.** Wrong supply, trickle-charge into a primary cell, missing pull-ups.
- **Tests.** Validation of implausible or failed reads, once that logic exists. Bench test of a real power cut.
- **Acceptance.** Time matches a known clock. Time survives a short power cut with the correct cell fitted. Loss of the RTC is visible as an invalid-time condition. The owner confirms the bench result. What the lights do when time is invalid is not decided here.

### Task 003 — RS485 sensor

- **Objective.** Read genuine temperature and humidity, and detect loss of communication.
- **Hardware.** Sensor and 3.3 V transceiver. Electrical checks first: grounds, A/B, transceiver supply, DE/RE, sensor supply.
- **Depends on.** Task 001. The sensor's protocol documentation or a captured frame before a parser is trusted. Library assessment follows section 10 once the protocol is known.
- **Risks.** Unknown register map, polarity, baud, and bus idle state. This is the highest protocol risk in V1.
- **Tests.** Frame parsing, range checks, and timeout behaviour on recorded or crafted frames. Bench test with the sensor connected and then unplugged.
- **Acceptance.** Readings change when the sensor is warmed or breathed on. Disconnecting it produces a communication fault within a defined timeout. The owner confirms both.

### Task 004 — Nextion link

- **Objective.** Bidirectional UART between the ESP32 and the Nextion, with the ESP32 remaining authoritative.
- **Hardware.** Nextion, only after TX and RX voltages are measured and found safe for the ESP32.
- **Depends on.** Task 001. Full pages and graphics are Task 007. This task proves the link.
- **Risks.** 5 V logic into a 3.3 V pin. Blocking reads in `loop()`.
- **Tests.** Command parsing and rejection of out-of-range values, once those commands exist. Bench test of a value pushed to the display and a button event received.
- **Acceptance.** The owner sees a display update from the ESP32 and an event received from the display. Disconnecting the display does not stop the rest of the firmware that exists at that point. If voltages are unsafe, the UART stays disconnected and that measurement is the recorded result, with a proposed interface circuit awaiting approval.

### Task 005 — Lighting hardware

- **Objective.** PWM brightness and warm/cool colour-temperature control on the lighting hardware that can do the job safely.
- **Hardware.** Supply, converter, MOSFET modules, and LED strip already on hand, assessed first. Electrical checks before full power: strip voltage versus converter voltage, MOSFET gate drive from 3.3 V, current, polarity, and temperature during a short run.
- **Depends on.** Task 001. Schedule behaviour is Task 006.
- **Risks.** Overvoltage on the strip, a MOSFET that does not enhance, current beyond the converter or the module.
- **Tests.** Duty-cycle calculations if any mapping logic exists beyond raw PWM. The dimming result is accepted on the bench.
- **Acceptance.** The owner sees each required channel dim across its range, with current inside the ratings of the supply path. If the parts on hand cannot meet brightness and colour temperature safely, the task stops at a written compatibility assessment and a proposed replacement. The requirement stays. No replacement is chosen inside the task without approval.

### Task 006 — Controller strategy

- **Objective.** Specify and then implement schedules, independent sunrise and sunset durations, operating modes, overrides, persistence, and the unresolved behaviours in section 8.
- **Hardware.** RTC and lighting outputs already accepted. Sensor attached so a sensor fault can be demonstrated.
- **Depends on.** Tasks 002, 003, and 005. The written strategy is approved before the implementation part of this task.
- **Risks.** Encoding an unapproved restart policy. Wearing out NVS by saving on every small adjustment.
- **Tests.** Lighting calculations, schedule evaluation, configuration validation, and state transitions against the approved specification, including mid-transition times.
- **Acceptance.** Host tests match the approved specification. On the board, the owner confirms schedule behaviour, a power cycle, a sensor disconnect, an invalid-RTC case, and manual override, each matching the decisions made at the start of this task.

### Task 007 — HMI development

- **Objective.** Nextion pages and custom graphics for the approved controls, bound to controller state.
- **Depends on.** Task 004 for the link, and Task 006 so the display edits an approved strategy rather than inventing one.
- **Risks.** Putting schedule logic on the display. UART handling that stalls `loop()`.
- **Tests.** Command parsing and state updates. Bench test of each control and of unplugging the display.
- **Acceptance.** The owner can view readings, time, and lighting status, and can adjust brightness, colour temperature, the schedule, both ramp durations, mode, and settings. Rejected values are not stored. The display, once reconnected, shows the controller's values. Lighting and sensing continue while the display is unplugged.

### Task 008 — Assembly and commissioning

- **Objective.** Mount and wire the controller permanently, document the arrangements already proven, and run reliability tests.
- **Depends on.** Tasks 001 through 007.
- **Risks.** A wiring change that undoes a bench-proven circuit. Heat in the enclosure.
- **Acceptance.** Wiring notes match the build and match the earlier bring-up records. The owner confirms power-cut, sensor-unplug, and display-unplug behaviour, plus a multi-hour run with no computer attached.

Networking, remote monitoring, misting, and mains lighting stay out of all of these tasks.

## 14. Development and learning methodology

**Decision.** Each task should leave the owner able to explain, for the work just done:

- The electrical interface and why the wiring is safe.
- What each component in that task does.
- The protocol, if there is one.
- Where the new code sits in the firmware architecture.
- The C++ used, in terms of the concepts actually applied.
- The control rule, when the task includes one.
- How the HMI is involved, when it is.
- How a failure is diagnosed.

Significant choices are explained in those terms. Hardware-dependent tasks are complete only when the project owner confirms the physical result.

## 15. Scope and complexity

**Decision.** The controller stays proportionate to a single vivarium: monitoring, lighting, a local display, and local configuration.

Prefer simplicity, reliability, predictable operation, maintainability, testability, a clear split of responsibilities, and learning value.

Leave out extra architectural layers, design patterns, concurrency, dependencies, frameworks, and hooks for features that are outside V1, unless a later approved task shows a concrete need.

## 16. Next step

Review this revised report. Task 000 is the next implementation task and starts only when you authorise it separately.

Until then: no repository edits, no firmware, no dependency installs, no PlatformIO project, no GPIO assignments, no restructuring, no branches, no commits, no push, no HMI implementation, and no replacement-hardware selection.
