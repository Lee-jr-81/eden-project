# Version 1 requirements

Approved functional requirements for the standalone vivarium controller. These stay in force if a part on hand cannot meet them. Hardware is changed by proposal and approval, not by shrinking this list.

Principles: [engineering-principles.md](engineering-principles.md).

Open behaviour, including how schedules are represented and what the outputs do after a fault or power loss, is listed in [../architecture/unresolved-decisions.md](../architecture/unresolved-decisions.md). Those items are not decided here.

## Environmental monitoring

- Acquire genuine temperature and humidity from a physical RS485 sensor.
- Hold the current readings.
- Detect communication failure.
- Detect invalid or unavailable readings.
- Present readings and communication status on the local HMI.

Historical telemetry is out of scope.

Changing readings show that the sensor is responding. They do not, by themselves, prove that the engineering units are correct. The checks for that are in [../../hardware/notes/verification-rules.md](../../hardware/notes/verification-rules.md).

## Lighting control

- Control brightness with PWM.
- Control colour temperature.
- Support manual lighting control.
- Support configurable lighting schedules.
- Support sunrise transitions and sunset transitions.
- Sunrise duration and sunset duration are configured independently of each other.
- Support manual overrides of scheduled operation.
- Lighting behaviour after restart is predictable. The specific rules for restart, faults, and lost configuration are still open and are specified before they are implemented.

The schedule representation, the number and arrangement of setpoints, and the interpolation method are not specified yet.

## Timekeeping

- Keep date and time on a DS3231 with battery backup.
- Run schedules without a network.
- Set date and time from the local HMI.
- Detect invalid or unavailable clock data.

What the lights do when the clock is invalid is an open decision.

## Configuration persistence

- Store configuration locally in ESP32 non-volatile storage.
- Keep that configuration across restart and power loss.
- Validate configuration before it is trusted.

The detailed schema, and the behaviour when stored data is missing or corrupt, are open decisions.

## Physical HMI

- The Nextion is the only Version 1 HMI.
- The HMI project is developed in Nextion Editor.
- Custom graphical assets are created where they are needed.
- The HMI presents environmental monitoring, lighting controls, schedule configuration, controller settings, and equipment and communication diagnostics.

The ESP32 executes every control strategy and holds the authoritative controller state. The display presents state and sends requests. The ESP32 validates changes and stores configuration.

The controller operates without the HMI, without a computer, without an external server, and without a network.

Electrical conditions for connecting the Nextion UART are in [../../hardware/notes/verification-rules.md](../../hardware/notes/verification-rules.md).

## Outside Version 1

The following are not part of Version 1, and this repository does not gain infrastructure for them in advance:

- React dashboards
- Browser-based HMIs
- Web application development
- Node.js as a runtime dependency of the controller
- Remote monitoring
- Networking infrastructure
- External servers
- External databases
- Supabase
- Historical telemetry storage
- Historical trend graphs
- Cloud services
- MQTT
- 230 V grow-light control
- Misting pump control

The retired Node.js demo and Next.js scaffold are outside Version 1. They are not in this working tree. Git history preserves them.
