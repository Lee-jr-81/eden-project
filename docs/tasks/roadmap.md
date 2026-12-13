# Development roadmap

Provisional sequence. Task numbers and boundaries can be split or reordered when hardware availability or a real dependency requires it. A task that depends on an interface waits until the project owner has accepted that interface on the bench.

Task 000 is complete and accepted. Task 001 is the next task and is not yet authorised. Each later task gets its own specification when it is time to do it. This page does not specify them.

| Task | Title | Objective |
| --- | --- | --- |
| 000 | Repository preparation | Complete. Legacy software archived, Git tracking cleaned, documentation established. |
| 001 | ESP32 bring-up | Pending authorisation. Compile, upload, serial diagnostics, and GPIO verification on the physical board. |
| 002 | Real-time clock integration | I²C communication and battery-backed timekeeping. |
| 003 | RS485 sensor integration | Genuine temperature and humidity acquisition. |
| 004 | Nextion integration | Bidirectional UART communication. |
| 005 | Lighting hardware | PWM, brightness, and colour temperature control. |
| 006 | Controller strategy | Scheduling, transitions, operating modes, and configuration persistence. |
| 007 | HMI development | Nextion graphics and operational controls. |
| 008 | Assembly and commissioning | Permanent mounting, wiring, and reliability testing. |

Firmware is not written far ahead of the hardware stage that can verify it. Networking, remote monitoring, misting, and mains lighting are outside every task in this list.

Bring-up checks that later acceptance criteria must include:

- Task 003 uses [../../hardware/notes/verification-rules.md](../../hardware/notes/verification-rules.md) for protocol, scaling, and a reference comparison. A changing reading is not treated as proof of correct units.
- Task 004 uses the same note for Nextion logic levels before any UART wire is connected. Supply voltage is not treated as the logic voltage.
- Task 006 does not start implementation of schedule, restart, override, or fault behaviour until those decisions are specified and approved. The open list is [../architecture/unresolved-decisions.md](../architecture/unresolved-decisions.md).

`firmware/` is created in Task 001. It is not part of this tree yet.
