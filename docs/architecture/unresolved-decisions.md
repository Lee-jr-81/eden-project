# Unresolved design decisions

These choices are open. Task 000 does not resolve them. They are specified and approved in the task that implements them, before that behaviour is coded. Until then they are not controller behaviour.

Predictable restart behaviour is an approved requirement. The rules that make it predictable are not.

| Topic | Status | Expected task |
| --- | --- | --- |
| Lighting schedule representation | Open | 006 |
| Number and arrangement of schedule setpoints | Open | 006 |
| Interpolation and transition behaviour | Open | 006 |
| Manual override persistence across power loss | Open | 006 |
| How the controller returns to automatic operation | Open | 006 |
| Lighting behaviour immediately after restart, including mid-transition | Open | 006 |
| Behaviour when RTC data is invalid or the RTC is unavailable | Open | 006 |
| Default output states when configuration or time is unavailable | Open | 006 |
| Recovery after sensor, RTC, or HMI communication faults | Open | 006 |
| Behaviour when stored configuration is missing or corrupt | Open | 006 |
| Detailed configuration schema | Open | 006 |

Sunrise duration and sunset duration are independently configurable. That requirement is approved. How a transition is calculated is still open.

No setpoint limit, shared ramp duration, persisted manual mode, or default output level is adopted by this repository.
