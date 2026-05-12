# START HERE (for you, the human)

This kit lets a sequence of AI agents (Copilot agent mode, or any other) rebuild NanoMatch from scratch, with all
context carried in files instead of chat history.

## What's in the kit

| File | What it is |
|---|---|
| `MASTER_PLAN.md` | The full spec: 8 phases, 23 sub-phases, each with files, interfaces, steps and acceptance commands. Plus a refinement backlog (R1–R8) for after the deadline |
| `PROGRESS_LEDGER.md` | Status board, environment facts, benchmark results, resume-claims tracker, append-only session log |
| `DECISIONS.md` | Your original 7 design decisions (with rebuild notes) + 14 new ones (D-8 … D-21) |
| `AGENTS.md` | The protocol every agent follows: orient → claim → build → verify → record → stop |
| `.github/copilot-instructions.md` | Copilot reads this automatically; it points to AGENTS.md |
| `INTERVIEW_NOTES.md` | Agents fill in "explain it back" notes and likely interview questions per phase |
| `scripts/gen_orders.py` | **Already written and verified.** Generates order streams plus the expected trades and checksum |

## One-time setup (10 minutes)

```bash
# In the WSL2 Ubuntu terminal. Keep the project in the Linux filesystem, NOT /mnt/c
mkdir -p ~/nanomatch && cd ~/nanomatch
# unzip the kit here (from Windows Downloads):
unzip /mnt/c/Users/<you>/Downloads/nanomatch_rebuild_kit.zip -d ~/nanomatch
git init && git add . && git commit -m "chore: add rebuild plan, ledger, decisions and generator"
code .          # opens VS Code connected to WSL
```

In VS Code: open Copilot Chat → switch to **Agent** mode → pick the strongest model you have.

## Running a session

Start a **fresh chat for each session** (that's the point: the files carry the context, not the chat). Paste:

> Continue the NanoMatch rebuild. Follow AGENTS.md exactly: read PROGRESS_LEDGER.md (Current State + last two
> session log entries), then do the next sub-phase from MASTER_PLAN.md, run its acceptance commands, and update the
> ledger, DECISIONS.md and INTERVIEW_NOTES.md before stopping. Do not commit.

After each session:
1. Skim the new session-log entry and `git diff`.
2. Run `ctest --preset debug` yourself.
3. Commit with the suggested message (or your own).

For **P0.1**, the agent will ask you to run some commands (some need `sudo`). Paste the output back to it.

## Tips

- One or two sub-phases per chat works best. When a chat gets long, start a new one; the ledger has everything.
- If an agent marks something `BLOCKED`, read its note. Often you just need to run a `sudo apt install`.
- Before recording benchmark numbers (P5.3, P6, P7.1): laptop plugged in, Windows power mode set to *Best performance*, heavy apps closed.
- Phase P3.4 (differential test) and P4.1 (oracle test) are what make the engine trustworthy. Don't let an agent skip them.
- After the deadline, refinement items R1 (no unordered_map) and R2 (bitmap levels) make the resume's "zero-allocation" and "O(1)" claims literally true.
