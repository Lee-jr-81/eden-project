# Development task methodology

Each task is specified and authorised on its own. This file is the format. It is not a specification for Tasks 001–008.

Hardware-dependent work is not complete because the firmware compiles or because automated tests pass. The project owner confirms physical acceptance.

Significant choices are explained so the owner can follow the electronics, the protocol, the firmware structure, the C++ actually used, the control rule, the HMI, and the way a failure is diagnosed.

## Task record

Create `docs/tasks/NNN-short-name.md` when a task is authorised. Include the sections that apply.

- Task identifier and title
- Objective
- Scope
- Technical requirements
- Implementation boundaries
- Dependencies
- Required hardware
- Technical risks
- Learning objectives
- Acceptance criteria
- Automated tests
- Physical hardware acceptance tests
- Documentation requirements
- Implementation results
- Outstanding issues
- Acceptance status

Acceptance status stays "ready for review" until the project owner accepts it. Do not mark a hardware task accepted from the bench of the coding agent alone.

## What a future task does not inherit

Unresolved control behaviour stays in [../architecture/unresolved-decisions.md](../architecture/unresolved-decisions.md) until the task that owns it specifies it and the owner approves it.

Provisional implementation notes in [../architecture/decisions.md](../architecture/decisions.md) are not requirements.

The roadmap in [roadmap.md](roadmap.md) is a sequence, not a set of authorised work orders.
