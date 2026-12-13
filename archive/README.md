# Archive

Retired software, kept so it can be read later. It is not part of the Version 1 controller. The applications were moved here with `git mv` and were not modified, built, or repaired.

- `edge-hub/` — Node.js console demo. It prints a simulated temperature and humidity. Source, tests, package manifest, and TypeScript config are unchanged.
- `dashboard/` — Next.js starter. The page is a heading. Source and project config are unchanged.
- `root-node/` — the repository-root `package.json` and lockfile. They only declared `@types/node`. They were moved off the active root so the controller project is not a Node package.

Local `node_modules` and Next.js build output may still exist on disk under these folders. They are gitignored. They are not part of the project history going forward. Older commits still contain the copies that were committed before Task 000. History was not rewritten.
