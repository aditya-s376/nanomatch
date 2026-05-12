# Copilot instructions — NanoMatch

This repo is rebuilt by a sequence of AI agent sessions. **Before doing anything, read `AGENTS.md`** at the repo root
and follow its session protocol exactly. Summary of what it requires:

1. Read `PROGRESS_LEDGER.md` §1 (Current State) and the last two §8 session log entries.
2. Read the next sub-phase in `MASTER_PLAN.md` (plus §1 matching rules, §2 ground rules, Appendix B gotchas)
   and the `DECISIONS.md` entries it cites.
3. Mark the sub-phase `IN_PROGRESS` in the ledger, implement **only** that sub-phase, and run its acceptance commands.
4. Update the ledger (§1, §2, §8, plus §4 / §6 when relevant), `DECISIONS.md` for any deviation, and the matching
   section of `INTERVIEW_NOTES.md`.
5. Do **not** commit. Suggest a commit message in the session log.

Non-negotiables: never invent benchmark numbers or test results; never weaken tests; benchmark only from
`build/release`; the matching rules in MASTER_PLAN §1 are frozen; do not rewrite `scripts/gen_orders.py`;
no `std::function` / virtual / exceptions / allocation on the hot path (except the documented `unordered_map`, D-7);
no multi-MB objects on the stack.

Build/test: `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug`.
