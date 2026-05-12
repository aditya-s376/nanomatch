# AGENTS.md — How to work on NanoMatch

You are one of several AI agents rebuilding **NanoMatch**, an ultra-low-latency C++20 limit order book.
Agents work **one after another**. You remember nothing from previous sessions. The repository files are
the only memory, so read them, and leave them better than you found them.

## The five files

| File | Role | You… |
|---|---|---|
| `AGENTS.md` | How to work (this file) | read every session; do not edit unless the human asks |
| `MASTER_PLAN.md` | **What** to build: phases, sub-phases, specs, acceptance criteria | read the section for your sub-phase; do not change specs silently |
| `PROGRESS_LEDGER.md` | **Where** we are: status board, results, session log | read §1 + the last 2 log entries first; update it at the end |
| `DECISIONS.md` | **Why** things are the way they are | read the entries your sub-phase references; append new ones |
| `INTERVIEW_NOTES.md` | Owner's interview prep | fill in your sub-phase's section before finishing |

## Session protocol (follow in order)

1. **Orient (read before writing any code).**
   - `PROGRESS_LEDGER.md` §1 *Current State* and the **last two** entries of §8 *Session Log*.
   - `MASTER_PLAN.md` §1, §2, and the full text of the **next sub-phase** (plus Appendix B gotchas).
   - The `DECISIONS.md` entries that sub-phase cites.
   - Run `git status` and the debug build + tests to confirm the starting state matches the ledger. If it doesn't, **stop and report the mismatch** in the ledger before changing anything.
2. **Claim.** In the ledger, set the sub-phase to `IN_PROGRESS` with your session id `S-NNN` (previous + 1).
3. **Build.** Implement only what that sub-phase specifies. Do not start the next sub-phase until the current one meets its acceptance criteria. Small helpers that are obviously needed are fine; note them.
4. **Verify.** Run **every** acceptance command listed for the sub-phase. Paste a one-line result of each into the session log. "It should work" is not verification.
5. **Record (mandatory, even if you failed).**
   - §2 status board: `DONE` (with evidence) or `BLOCKED` (with exact reason).
   - §1 Current State: overwrite all fields, including a concrete **handoff note**.
   - §8: append a session entry using the template.
   - §4: add any benchmark numbers you measured (measured only).
   - §6 + `DECISIONS.md`: any deviation from the plan.
   - `INTERVIEW_NOTES.md`: your sub-phase's section.
6. **Stop.** Do **not** commit. Suggest a commit message in the log; the human commits (D-20).
   If the context allows, you may continue to the next sub-phase, repeating steps 2–5 for each one, so the ledger is always correct even if you are cut off.

## Hard rules

- **Never fabricate results.** No benchmark number, test count or "passes" claim without having run the command in this session.
- **Never weaken, skip or delete a test to get green.** If a test is wrong, fix it and explain why in the log.
- **Benchmarks only from `build/release`.** Never benchmark Debug/ASan builds.
- **The matching rules in MASTER_PLAN §1 are frozen.** Changing them requires updating the Python oracle, a DECISIONS entry, and the human's approval.
- **Do not rewrite `scripts/gen_orders.py`.** It is verified. Extend it only if a sub-phase says so.
- **Hot path discipline** (`submit`, `cancel`, ring `try_push/try_pop`): no `std::function`, no virtual calls, no exceptions, no `new`/`malloc` (the D-7 `unordered_map` is the one known exception until R1), no I/O, no `std::endl`.
- **No big objects on the stack** (FastOrderBook, ring buffers): use `std::make_unique`.
- Keep both engines passing the conformance, differential and oracle tests at all times after P4.1.
- If you are stuck after ~3 serious attempts on the same error, mark the sub-phase `BLOCKED` with the exact error text, what you tried, and your best hypothesis. Then stop. A precise BLOCKED entry is worth more than a broken workaround.
- Ask the human (rather than guessing) only for things the repo cannot answer: machine facts, sudo commands, pushing to GitHub.

## Style

- C++20, namespace `nm`, `#pragma once`, include paths relative to `src/`.
- `snake_case` functions and variables, `PascalCase` types, `UPPER_CASE` constants, trailing `_` for private members.
- Every non-obvious hot-path line gets a short comment explaining *why* (the owner must be able to explain it in interviews).
- Tests: GoogleTest; one file per area as listed in MASTER_PLAN §3; descriptive test names.

## Canonical commands

```bash
cmake --preset debug   && cmake --build --preset debug -j   && ctest --preset debug     # develop
cmake --preset release && cmake --build --preset release -j && ctest --preset release   # benchmarks
cmake --preset tsan    && cmake --build --preset tsan -j    && ctest --preset tsan      # concurrency
rm -rf build/<preset>                                                                    # stale cache
```

## Environment facts that matter

- The owner's machine is **WSL2 on Windows**, Intel i5-13420H (hybrid P/E cores), 16 GB. The repo lives at `~/nanomatch` (Linux filesystem).
- `perf` is probably unavailable or limited, so use cachegrind (P7.1). `cpupower` is unavailable.
- The owner mainly uses **GitHub Copilot (agent mode)**. Commands needing `sudo` should be handed to the human.

## Handoff quality bar

The next agent should be able to continue **without reading your chat**. Your handoff note must say:
what is done, what is half-done (file + function), what to run first, and the next concrete action.
