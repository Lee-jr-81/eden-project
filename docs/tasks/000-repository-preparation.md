# Task 000 — Repository preparation

## Objective

Prepare the repository for embedded firmware, hardware bring-up, and Nextion development. Separate the retired Node.js and Next.js projects from the active tree. Keep Git history. Leave a documented starting point for Task 001.

## Scope

Repository layout, Git tracking, and project documentation. No firmware and no hardware decisions beyond recording what is already known to be unverified.

## Technical requirements

- Preserve every existing commit. Do not rewrite history.
- Move `edge-hub` and `dashboard` into `archive/` with Git-aware renames. Do not edit those applications.
- Stop tracking `node_modules` and the Vitest cache that was committed inside it. Leave the blobs in older commits.
- Add a root `.gitignore` for dependencies, PlatformIO output, caches, secrets, and machine-local junk. Do not ignore shared source, assets, or documentation.
- Record approved requirements, principles, architecture, unresolved decisions, the hardware inventory, the roadmap, and this task format.
- Preserve the revised audit as the approved baseline.
- Do not turn provisional recommendations or open control-strategy questions into approved behaviour.

## Implementation boundaries

No PlatformIO project, GPIO assignments, drivers, protocols, control strategy, NVS implementation, HMI screens, replacement-hardware selection, networking, or commits. Task 001 is not started.

`firmware/`, `hmi/`, `hardware/wiring/`, and `hardware/datasheets/` are not created. They get files when a later task has something to put in them.

## Dependencies

Approval of the revised repository audit, then authorisation of this task. Both were given before the work started.

The working tree on `main` at `53699ef` was clean and even with `origin/main` before any change.

## Required hardware

None.

## Technical risks

- A rename that also edits archived source. Checked: archived application files are renames at 100% similarity, with no content diff.
- `git rm --cached` on `node_modules` deleting files from disk. Checked: the command was `--cached` only. The directories are still on disk and are ignored.
- Ignoring a shared project file by accident. The root `.gitignore` does not ignore `.vscode` settings, documentation, or source assets.
- Treating the audit's "Task 000 is not yet authorised" sentences as still in force. A preface on the preserved audit records that those sentences describe approval time, and that this task was authorised afterwards. The audit body is unchanged.

## Learning objectives

- How a Git rename keeps history without rewriting it.
- Why generated dependencies stay out of the index while remaining in old commits.
- Where requirements, open decisions, and hardware questions live, and how those three are kept apart.

## Acceptance criteria

- Existing Git history is intact.
- Legacy software is under `archive/` and unmodified.
- Generated dependencies and caches are not tracked.
- A root `.gitignore` exists and matches those artifacts.
- The root README describes the revised project and does not claim the controller is built.
- The revised audit is preserved.
- Requirements, principles, architectural decisions, and unresolved decisions are documented separately.
- The hardware inventory does not state unverified electrical facts as measurements.
- The roadmap and this task format exist.
- No firmware project exists.
- No unapproved operating behaviour has been specified.

## Automated tests

None. This task does not add testable controller behaviour.

## Physical hardware acceptance tests

None.

## Documentation requirements

The documents listed under implementation results. This file is the task record.

## Implementation results

Completed on `main`. The project owner accepted the work, including the move of the root Node manifests to `archive/root-node/`. This commit records that acceptance. The parent commit before this one is `53699ef`.

- `edge-hub/` and `dashboard/` moved with `git mv`. Similarity 100%. No lines changed inside those applications.
- The repository-root `package.json` and `package-lock.json`, which only declared `@types/node`, moved to `archive/root-node/`. The project owner approved that move.
- `node_modules` removed from the index: 140 paths at the repository root and 1,024 paths under `edge-hub`, including the committed Vitest cache at `edge-hub/node_modules/.vite/`. Files remain on disk. Nothing under `node_modules` is tracked. `git check-ignore` matches the root rule and the archived dashboard ignore rules.
- Root `.gitignore` added.
- Documentation added under `docs/` and `hardware/notes/`.
- `README.md` replaced. The previous text was one line: "An environment controller for my vivarium and house plants".
- `firmware/` does not exist. `platformio.ini` does not exist.
- History before this commit is `52ce767`, `3a4b174`, and `53699ef`. Those commits were not rewritten.

Staged summary: 12 added, including this file, 1 modified, 36 renames, and 1,164 index deletions.

## Outstanding issues

- Local `node_modules` (root and `archive/edge-hub`) and `archive/dashboard/node_modules` plus `archive/dashboard/.next` remain on disk. They are ignored. The project owner approved leaving them there.
- Git warned that new text files use LF and will be normalised to CRLF on checkout while `core.autocrlf` is set. The project owner confirmed that Git line-ending configuration stays unchanged.
- Empty directories from the intended layout (`firmware/`, `hmi/`, `hardware/wiring/`, `hardware/datasheets/`) are absent on purpose. `firmware/` is created in Task 001.

## Acceptance status

Accepted by the project owner. The relocation of the root Node.js manifests into `archive/root-node/` is approved.

Task 001 — ESP32 bring-up is not authorised. It starts only with a separate authorisation.

## Amendment — archive removed from the working tree

After acceptance, the project owner directed that the working tree not keep a second copy of the retired software. Git history already preserves it. This amendment does not change the record above: Task 000 did create `archive/`, and that commit still contains it.

The cleanup then:

- Deleted `archive/edge-hub/`, `archive/dashboard/`, `archive/root-node/`, and `archive/README.md` from the working tree.
- Deleted the ignored Node and Next.js artifacts that had been left on disk: the root `node_modules/`, `archive/edge-hub/node_modules/`, `archive/dashboard/node_modules/`, `archive/dashboard/.next/`, and `archive/dashboard/next-env.d.ts`.
- Removed `.gitignore` rules that applied only to that retired stack.

The outstanding-issues note that those artifacts could remain on disk described the accepted Task 000 tree. It is left in place. Those files are no longer on disk.
