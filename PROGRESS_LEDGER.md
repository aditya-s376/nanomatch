# NanoMatch — Progress Ledger

> The single source of truth for **where the project is**. Every agent session starts by reading
> §1 and the last two entries of §8, and ends by updating §1, §2 and appending to §8.
> Rules for editing this file are in `AGENTS.md` → "Ledger protocol".

Status values: `TODO` · `IN_PROGRESS` · `DONE` · `BLOCKED` · `SKIPPED` (skipping needs a reason in Notes)

---

## 1. Current State  *(overwrite this block every session)*

| Field | Value |
|---|---|
| Last updated | 2026-12-03 |
| Last session | S-022 |
| Active sub-phase | none |
| **Next sub-phase** | **P7.1** |
| Debug build | `build/debug` configured, built, and tested after P6.3 (ASan/UBSan) |
| Release build | `build/release` configured and built after P6.3; both 10M CLI modes completed |
| Tests | `ctest --preset debug`: 87/87 passed; `ctest --preset tsan`: 87/87 passed with no reported data races. Both pipeline engines match the 10k fixture oracle. |
| Blockers | none; `perf` is unavailable on this WSL2 host. |
| Handoff note | P6.1–P6.3 are complete: SPSC queue, Release benchmark, three-thread pipeline, and CLI are implemented and tested. No work is half-done. Run the Debug baseline, then begin P7.1 cache profiling with cachegrind because `perf` is unavailable. |

---

## 2. Sub-phase Status Board

| ID | Title | Status | Session | Evidence / Notes |
|---|---|---|---|---|
| P0.1 | Environment check | DONE | S-003 | Owner-provided checks: Ubuntu 26.04.1 on WSL2, g++ 15.2.0, CMake 4.2.3, Python 3.14.4, Valgrind 3.26.0; repo in `/home`; perf executable unavailable (`none`). |
| P0.2 | Repository scaffold (CMake, presets, smoke test) | DONE | S-004 | Debug build/test passed 1/1; Release benchmark printed `BM_Version`; Debug executable printed `nanomatch 0.1.0`. |
| P0.3 | CI workflow | DONE | S-005 | PyYAML parsed `.github/workflows/ci.yml` successfully; remote GitHub Actions run awaits push. |
| P1.1 | Core types, concept, checksum, replay helper | DONE | S-006 | Debug build passed; smoke, checksum known-vector and replay event tests passed (3/3). |
| P1.2 | BaselineOrderBook | DONE | S-007 | Debug build succeeded; temporary crossing-buy test confirms a trade executes at the resting ask price (4/4 tests passed). |
| P1.3 | Conformance test suite | DONE | S-008 | 19 typed tests run on BaselineOrderBook; all 22 debug tests passed under ASan/UBSan. |
| P2.1 | ArenaAllocator | DONE | S-009 | Added the aligned bump allocator and 8 focused tests; final debug build and ASan/UBSan suite passed 30/30. |
| P2.2 | ArenaArray | DONE | S-010 | Added fixed-capacity arena-backed array and 5 focused tests; final debug build and ASan/UBSan suite passed 35/35. |
| P3.1 | FastOrderBook structs + level lifecycle | DONE | S-011 | Added structs, arena-backed level/pointer storage, sorted active-level lifecycle, and 2 focused tests; final debug build and ASan/UBSan suite passed 37/37. |
| P3.2 | submit(): match then rest | DONE | S-012 | Implemented submit validation, matching, FIFO fills, tombstone/head updates, limit resting and LevelFull rejection; final debug build and ASan/UBSan suite passed 44/44. |
| P3.3 | cancel(), queries, clear() | DONE | S-013 | Implemented indexed cancellation, cached queries, and arena reset/reinitialization; final debug build and ASan/UBSan suite passed 47/47. |
| P3.4 | Conformance + fast-only + differential tests ★ | DONE | S-014 | FastOrderBook now runs all 19 typed tests; added four fast-only tests and 20 seeds × 20,000 randomized differential operations. Debug ASan/UBSan and Release suites both passed 70/70. |
| P4.1 | Dataset fixtures + oracle test ★ | DONE | S-015 | Added generated 10k fixture + expected JSON and typed oracle coverage for both engines. Fixture reports checksum `0x4d44027129025789`, 3,809 trades; debug and release suites pass 72/72. Generated 1m/10m datasets are gitignored. |
| P4.2 | MappedFile + CsvEventParser | DONE | S-016 | Added move-only RAII mmap reader, zero-copy string_view CSV parser, newline-count-reserved `load_events`, I/O/parser tests, and switched oracle replay to mmap. Debug and release suites both pass 80/80. |
| P5.1 | Google Benchmark microbenchmarks | DONE | S-017 | Release acceptance command ran all four benchmarks for both engines with non-zero results; Release tests passed 80/80. |
| P5.2 | Throughput + latency harness | DONE | S-018 | Both engines passed expected-checksum validation on 1M and 10M datasets; throughput and latency tables printed; Debug and Release suites passed 80/80. |
| P5.3 | Run script + recorded results | DONE | S-019 | Script ran successfully; 10-repetition micro medians and 1M/10M throughput + latency results are recorded in §4a–§4c. |
| P6.1 | SPSC ring buffer (+ TSan) | DONE | S-020 | Added the power-of-two SPSC ring, thread utilities, FIFO/full/empty/wraparound tests, and a 10M-value concurrent transfer test; Debug and TSan suites passed 84/84, with no TSan reports. |
| P6.2 | Ring buffer benchmark | DONE | S-021 | Release `bench_ring_buffer` ran for five repetitions. Median: 12.9576M events/s threaded; 125.462M events/s same-thread; results and conditions in §4d. |
| P6.3 | Three-thread pipeline + CLI | DONE | S-022 | Reader/engine/consumer pipeline and single/pipeline CLI modes implemented. Both 10M Release modes matched checksum `0x5424ac7363cb1a31`; Debug and TSan suites passed 87/87. |
| P7.1 | Cache profiling | TODO | | |
| P7.2 | README | TODO | | |
| P7.3 | Interview notes + resume check | TODO | | |
| R1 | Flat order index (no unordered_map) | TODO (post-deadline) | | |
| R2 | Bitmap level linking | TODO (post-deadline) | | |
| R3 | Level compaction | TODO (post-deadline) | | |
| R4 | SPSC tuning + pinning | TODO (post-deadline) | | |
| R5 | Huge pages / mlock | TODO (post-deadline) | | |
| R6 | ITCH 5.0 parser | TODO (post-deadline) | | |
| R7 | Modify / STP / multi-symbol | TODO (post-deadline) | | |
| R8 | Native-Linux perf run + resume rewrite | TODO (post-deadline) | | |

---

## 3. Environment Facts  *(filled in P0.1; update if the machine changes)*

| Fact | Value |
|---|---|
| Host | Windows + WSL2, Intel Core i5-13420H; 12 logical CPUs reported |
| WSL kernel (`uname -r`) | 6.18.58.1-microsoft-standard-WSL2 |
| Distro | Ubuntu 26.04.1 LTS |
| Repo path (must be under `~`, not `/mnt/c`) | `~/nanomatch` (owner terminal prompt) |
| g++ version | 15.2.0 |
| cmake version | 4.2.3 |
| python3 version | 3.14.4 |
| `nproc` | 12 |
| L1d / L2 / L3 (lscpu) | 288 KiB (6 instances) / 7.5 MiB (6 instances) / 12 MiB (1 instance) |
| perf outcome (`full` / `software-only` / `none`) | `none` (perf executable not installed; hardware counters not tested) |
| valgrind version | 3.26.0 |
| CPU frequency pinning possible? | No (WSL2: cpupower unavailable). Mitigation: plugged in + Windows "Best performance" + medians |
| GitHub FetchContent works? | Yes; debug and release configure/build downloaded GoogleTest and Google Benchmark successfully |

---

## 4. Benchmark Results  *(append-only; measured numbers ONLY; Release build only)*

Conditions column: power state, Windows power mode, repetitions, anything unusual.

### 4a. Microbenchmarks (Google Benchmark, ns per op, median of repetitions)
| Date | Session | Benchmark | Baseline ns/op | Fast ns/op | Speedup | Conditions |
|---|---|---|---|---|---|---|
| 2026-12-03 | S-017 | AddResting | 54.98 | 42.79 | 1.285x | CPU time; WSL2; 5 repetitions; CPU frequency not pinned; host power state not recorded |
| 2026-12-03 | S-017 | CancelResting | 192.52 | 54.85 | 3.510x | CPU time; WSL2; 5 repetitions; CPU frequency not pinned; host power state not recorded |
| 2026-12-03 | S-017 | MatchSweep | 42.62 | 43.49 | 0.980x | CPU time; WSL2; 5 repetitions; CPU frequency not pinned; host power state not recorded |
| 2026-12-03 | S-017 | ReplayFixture | 106.08 | 51.03 | 2.079x | CPU time; WSL2; 5 repetitions; CPU frequency not pinned; host power state not recorded |
| 2026-12-03 | S-019 | AddResting | 57.75 | 41.71 | 1.384x | CPU time; Release; 10 repetitions; WSL2; CPU frequency unpinned; host power state not recorded |
| 2026-12-03 | S-019 | CancelResting | 206.00 | 57.84 | 3.561x | CPU time; Release; 10 repetitions; WSL2; CPU frequency unpinned; host power state not recorded |
| 2026-12-03 | S-019 | MatchSweep | 42.47 | 48.75 | 0.871x | CPU time; Release; 10 repetitions; WSL2; CPU frequency unpinned; host power state not recorded |
| 2026-12-03 | S-019 | ReplayFixture | 114.92 | 62.97 | 1.825x | CPU time; Release; 10 repetitions; WSL2; CPU frequency unpinned; host power state not recorded |

### 4b. Throughput (bench_throughput, events/sec, median of runs)
| Date | Session | Dataset | Baseline ev/s | Fast ev/s | Speedup | Checksum OK? | Conditions |
|---|---|---|---|---|---|---|---|
| 2026-12-03 | S-018 | orders_1m.csv | 9,547,468.61 | 18,211,173.60 | 1.907x | Yes, all runs | WSL2; 5 runs; CPU frequency unpinned; min/max: baseline 6,670,335.31/10,279,956.21, fast 16,273,322.56/25,098,489.61 ev/s |
| 2026-12-03 | S-018 | orders_10m.csv | 8,719,044.09 | 19,408,078.45 | 2.226x | Yes, all runs | WSL2; 5 runs; CPU frequency unpinned; min/max: baseline 8,562,762.31/9,217,315.50, fast 16,541,314.87/21,796,490.13 ev/s |
| 2026-12-03 | S-019 | orders_1m.csv | 7,900,702.33 | 14,438,701.61 | 1.828x | Yes, all runs | Script; WSL2; 5 runs; CPU frequency unpinned; min/max: baseline 5,378,543.91/10,050,454.89, fast 11,684,712.61/18,404,027.74 ev/s |
| 2026-12-03 | S-019 | orders_10m.csv | 8,591,845.55 | 15,953,550.20 | 1.857x | Yes, all runs | Script; WSL2; 5 runs; CPU frequency unpinned; min/max: baseline 7,251,093.25/9,954,422.24, fast 13,413,393.59/18,100,084.75 ev/s |

### 4c. Latency (bench_throughput --latency, ns, includes timer overhead)
| Date | Session | Dataset | Engine | p50 | p90 | p99 | p99.9 | max | timer overhead |
|---|---|---|---|---|---|---|---|---|---|
| 2026-12-03 | S-018 | orders_1m.csv | baseline | 111.83 | 245.87 | 439.66 | 900.76 | 424,747.94 | 25.28 ns (66 cycles; included) |
| 2026-12-03 | S-018 | orders_1m.csv | fast | 49.02 | 119.49 | 305.62 | 732.25 | 265,892.86 | 25.28 ns (66 cycles; included) |
| 2026-12-03 | S-018 | orders_10m.csv | baseline | 101.11 | 214.47 | 386.81 | 726.89 | 571,806.71 | 24.51 ns (64 cycles; included) |
| 2026-12-03 | S-018 | orders_10m.csv | fast | 52.09 | 139.40 | 397.53 | 1,143.57 | 555,731.58 | 24.51 ns (64 cycles; included) |
| 2026-12-03 | S-019 | orders_1m.csv | baseline | 209.87 | 507.83 | 1,017.20 | 2,372.96 | 1,121,408.17 | 33.70 ns (88 cycles; included) |
| 2026-12-03 | S-019 | orders_1m.csv | fast | 37.53 | 94.98 | 316.34 | 1,023.33 | 418,048.74 | 33.70 ns (88 cycles; included) |
| 2026-12-03 | S-019 | orders_10m.csv | baseline | 104.17 | 262.72 | 595.91 | 1,204.08 | 726,387.23 | 10.72 ns (28 cycles; included) |
| 2026-12-03 | S-019 | orders_10m.csv | fast | 44.43 | 126.38 | 398.29 | 1,105.27 | 4,599,896.15 | 10.72 ns (28 cycles; included) |

### 4d. Concurrency
| Date | Session | Benchmark | Result | Conditions |
|---|---|---|---|---|
| 2026-12-03 | S-021 | BM_SPSC_Throughput | 12.9576M events/s | Release; median of 5; min-time 0.2s; real-time; 1M OrderEvents/iteration; 64K ring; WSL2, CPU frequency unpinned; throughput CV 5.12% |
| 2026-12-03 | S-021 | BM_SPSC_SameThread | 125.462M events/s | Release; median of 5; min-time 0.2s; real-time; 1M OrderEvents/iteration; 64K ring; WSL2, CPU frequency unpinned; throughput CV 16.27% |
| 2026-12-03 | S-022 | CLI single (fast, 10M) | load/parse 1366.553 ms; replay 452.026 ms; replay 22,122,608.149 events/s | Release; WSL2; no thread pinning; checksum OK `0x5424ac7363cb1a31` |
| 2026-12-03 | S-022 | CLI pipeline (fast, 10M) | 1546.280 ms; 6,467,133.845 events/s | Release; WSL2; no thread pinning; timer from first event push to trade sentinel (excludes initial mmap); checksum OK `0x5424ac7363cb1a31` |

### 4e. Cache profile
| Date | Session | Tool (perf / cachegrind) | Dataset | Engine | D1 miss rate | LL miss rate | Notes |
|---|---|---|---|---|---|---|---|

---

## 5. Resume Claims Tracker  *(finalised in P7.3)*

Original bullets (April–June 2026 resume):

| # | Claim on resume | Status (TRUE / PARTLY / FALSE / UNVERIFIED) | Evidence / what is actually true | Fix (code or wording) |
|---|---|---|---|---|
| C1 | Limit order book matching engine in C++20 | UNVERIFIED | | |
| C2 | Order-insertion latency ~2× better: 84 ns `std::map` baseline → sub-40 ns | UNVERIFIED (old machine; re-measure) | | |
| C3 | Zero-allocation hot path | FALSE for now (`unordered_map` index allocates per insert, D-7) | | R1, or reword |
| C4 | Lock-free hot path | UNVERIFIED (the engine is single-threaded; lock-free applies to the SPSC pipeline) | | Reword precisely |
| C5 | 64-byte cache-aligned arena allocator eliminating heap/syscall overhead | UNVERIFIED | | |
| C6 | Lock-free SPSC ring buffer with std::atomic memory ordering | UNVERIFIED | | |
| C7 | Deterministic O(1) insert/cancel/match | PARTLY (new-level insert scans to a neighbour, D-6; match is O(fills)) | | R2, or reword |
| C8 | Hybrid flat-array + intrusive linked-list book, pointer-mapped tombstone deletion | UNVERIFIED | | |
| C9 | Reduced L1 cache misses under load | UNVERIFIED (needs P7.1 numbers) | | |
| C10 | Benchmarked vs STL baseline with Google Benchmark | UNVERIFIED | | |

---

## 6. Deviations From Plan  *(append-only; every deviation also gets a DECISIONS.md entry if it is a design change)*

| Date | Session | Sub-phase | What changed vs MASTER_PLAN | Why | DECISIONS ref |
|---|---|---|---|---|---|

---

## 7. Known Issues / Tech Debt  *(living list; remove when fixed, noting the session)*

| ID | Description | Severity | Found in | Planned fix |
|---|---|---|---|---|
| K1 | Order index is `std::unordered_map` → allocates on the hot path | medium | design (D-7) | R1 |
| K2 | New price level insert scans the flat array to the nearest active neighbour → O(distance) | low | design (D-6) | R2 |
| K3 | No compaction: a level that never empties can hit LEVEL_CAPACITY (→ `LevelFull`) | low (generator keeps max slots < 1000) | design (D-13) | R3 |

---

## 8. Session Log  *(append-only, newest at the bottom; never edit old entries)*

Copy this template for every session:

```markdown
### S-NNN — YYYY-MM-DD HH:MM — <agent/model, e.g. "Copilot (GPT-x) agent mode">
- **Sub-phases:** P?.? (DONE), P?.? (IN_PROGRESS → reason)
- **Did:** 3–6 bullets of what was actually done
- **Files touched:** list
- **Verification run:** exact commands + one-line result each (e.g. `ctest --preset debug` → 41/41 passed)
- **Numbers measured:** none / see §4 row(s) added
- **Deviations / decisions:** none / D-NN added
- **Problems hit:** what broke and how it was fixed (helps the next agent)
- **Open issues:** anything left unfinished, with file:line if possible
- **Suggested commit message:** `feat(core): ...`   ← the human commits
- **Next step:** the exact sub-phase ID + first concrete action
```

### S-000 — 2026-12-03 — Claude (planning session, no code)
- **Sub-phases:** none (planning)
- **Did:** Rebuilt the project plan from the original setup guide, decisions log and resume. Verified the CMake/presets/GoogleTest/Google Benchmark scaffold builds and tests green in the debug, release and tsan presets (GCC 13.3, CMake 3.28). Wrote and verified `scripts/gen_orders.py`: its oracle matched an independent brute-force matcher exactly on 10k- and 30k-event streams.
- **Files touched:** AGENTS.md, MASTER_PLAN.md, PROGRESS_LEDGER.md, DECISIONS.md, INTERVIEW_NOTES.md, START_HERE.md, .github/copilot-instructions.md, scripts/gen_orders.py, .gitignore
- **Verification run:** scaffold `ctest --preset debug` → 1/1 passed; `gen_orders.py --events 10000 --seed 7` → checksum 0x4d44027129025789
- **Numbers measured:** none (no engine yet)
- **Deviations / decisions:** D-8 … D-21 added on top of the original D-1 … D-7
- **Open issues:** none
- **Suggested commit message:** `chore: add rebuild plan, ledger, decisions and generator`
- **Next step:** P0.1. The human runs the environment commands and pastes the output to the agent.

### S-001 — 2026-12-03 — Copilot agent
- **Sub-phases:** P0.1 (BLOCKED → starting-state mismatch)
- **Did:**
  - Rechecked the worktree and repository file list.
  - Found that S-000 reports a verified CMake/presets/test scaffold, but the current tree has no CMake files, `src/`, or `tests/`.
  - Recorded the mismatch and stopped before running environment checks or changing project files.
- **Files touched:** PROGRESS_LEDGER.md
- **Verification run:** `git status --short --branch` → only initial kit files staged as additions; no CMake/build/test scaffold present in the tree.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** The debug build/test starting baseline required by AGENTS.md cannot run because the reported scaffold is absent.
- **Open issues:** Human confirmation needed on whether the missing scaffold is intentional or should be restored before P0.1.
- **Suggested commit message:** `docs: record P0.1 starting-state discrepancy`
- **Next step:** Confirm/reconcile the missing scaffold against the S-000 log; then resume P0.1 and collect the environment-check output.

### S-002 — 2026-12-03 — Copilot agent
- **Sub-phases:** P0.1 (BLOCKED → required tools missing)
- **Did:**
  - Owner clarified that the current plan-only tree is intentional; the prior scaffold verification was performed on the planning agent's server.
  - Recorded the owner-provided WSL/tool output in §3.
  - Confirmed P0.1 cannot be completed yet because g++ and CMake are missing; distro information is also pending.
- **Files touched:** PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:** Owner-provided P0.1 command output → kernel, Python, CPU/thread/cache details received; g++, CMake, perf and Valgrind commands report not installed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** The debug build/test baseline cannot run because this checkout intentionally has no build scaffold. Toolchain checks also show g++ and CMake are missing.
- **Open issues:** Install `build-essential`, `cmake`, `valgrind` and `ninja-build`; provide distro and rerun version/perf/Valgrind checks. `perf` outcome is recorded as `none` because the executable is absent, not because hardware counters were tested.
- **Suggested commit message:** `docs: record P0.1 environment findings`
- **Next step:** Complete the required tool installation/checks, fill remaining §3 facts, and mark P0.1 done only when the minimum toolchain requirements are met.

### S-003 — 2026-12-03 — Copilot agent
- **Sub-phases:** P0.1 (DONE)
- **Did:**
  - Recorded the owner-provided tool versions and distro.
  - Confirmed the repository is under `/home` and therefore on the Linux filesystem.
  - Recorded `perf` as unavailable (`none`); hardware counter support was not tested.
- **Clarification:** S-001 updated only the ledger to record the mismatch before stopping; no implementation files were changed.
- **Files touched:** PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:** Owner-provided checks → g++ 15.2.0, CMake 4.2.3, Valgrind 3.26.0, Ubuntu 26.04.1 LTS, `/home/aditya/nanomatch`; `perf` command not found. `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** Debug build/tests cannot run because the owner confirmed this checkout intentionally contains only the planning kit; P0.2 creates the scaffold.
- **Open issues:** GitHub FetchContent connectivity not tested; the scaffold does not exist yet.
- **Suggested commit message:** `docs: record P0.1 environment results`
- **Next step:** P0.2 — create the CMake scaffold, presets and smoke test; then run its listed acceptance commands.

### S-004 — 2026-12-03 — Copilot agent
- **Sub-phases:** P0.2 (DONE)
- **Did:**
  - Added the CMake project, four configure/build/test presets, core library and version executable.
  - Added the GoogleTest smoke test and Google Benchmark version benchmark.
  - Preserved the existing `.gitignore`, which already contains all P0.2-required patterns.
  - Confirmed FetchContent downloaded GoogleTest and Google Benchmark successfully.
- **Files touched:** CMakeLists.txt, CMakePresets.json, src/CMakeLists.txt, src/core/version.h, src/core/version.cpp, src/main.cpp, tests/CMakeLists.txt, tests/test_smoke.cpp, benchmarks/CMakeLists.txt, benchmarks/bench_order_book.cpp, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → configure/build succeeded; 1/1 test passed.
  - `cmake --preset release && cmake --build --preset release -j && ./build/release/benchmarks/bench_order_book` → configure/build succeeded; printed a `BM_Version` row.
  - `./build/debug/src/nanomatch` → printed `nanomatch 0.1.0`.
  - `git diff --check` → passed.
- **Numbers measured:** No project performance metrics; the version benchmark was run only to verify the required benchmark output.
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** none for P0.2.
- **Suggested commit message:** `build: add CMake scaffold and smoke test`
- **Next step:** P0.3 — read its full spec and acceptance criteria, then add the CI workflow.

### S-005 — 2026-12-03 — Copilot agent
- **Sub-phases:** P0.3 (DONE)
- **Did:**
  - Added the GitHub Actions workflow for push and pull-request events.
  - Configured its matrix for `ci` and `release` presets on Ubuntu 24.04, disabling benchmark targets in the release job.
  - Updated the P0 interview notes and progress ledger.
- **Files touched:** .github/workflows/ci.yml, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → configure/build succeeded; 1/1 test passed.
  - `python3 -c "import yaml,sys;yaml.safe_load(open('.github/workflows/ci.yml'))"` → exited 0; YAML parsed successfully.
  - `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** GitHub Actions has not run remotely; the workflow will run after the human pushes.
- **Suggested commit message:** `ci: add GitHub Actions build and test workflow`
- **Next step:** P1.1 — read its full specification and cited decisions, then implement the core types, concept, checksum and replay helper.

### S-006 — 2026-12-03 — Copilot agent
- **Sub-phases:** P1.1 (DONE)
- **Did:**
  - Added the shared core order/event/result types and the `OrderBookLike` concept.
  - Added FNV trade checksum, `Trade` equality, and a test-only `TradeRecorder`.
  - Added the generic event replay helper.
  - Added a checksum known-vector test and replay routing test using a compile-time concept-checking stub.
- **Files touched:** src/core/types.h, src/core/book_concept.h, src/core/trade_checksum.h, src/core/replay.h, tests/test_helpers.h, tests/test_smoke.cpp, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 1/1 passed.
  - After changes, `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 3/3 passed, including `Checksum.KnownVector`.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** none for P1.1.
- **Suggested commit message:** `feat(core): add shared order book interfaces and replay`
- **Next step:** P1.2 — read its full spec and acceptance criteria, then implement the STL `BaselineOrderBook`.

### S-007 — 2026-12-03 — Copilot agent
- **Sub-phases:** P1.2 (DONE)
- **Did:**
  - Implemented the STL `BaselineOrderBook` with ordered price maps, FIFO deques and an id index.
  - Implemented matching, limit remainder resting, IOC remainder discard, cancel, clear and book queries.
  - Added the baseline translation unit to `src/CMakeLists.txt`.
  - Added the temporary crossing-buy test; it will be folded into P1.3's conformance suite.
- **Files touched:** src/core/baseline_order_book.h, src/core/baseline_order_book.cpp, src/CMakeLists.txt, tests/test_smoke.cpp, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 3/3 passed.
  - After changes, `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 4/4 passed, including `BaselineOrderBook.CrossingBuyTradesAtAskPrice`.
  - `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** P1.2 source changes were verified in Debug; Release has not been rebuilt after these changes.
- **Suggested commit message:** `feat(core): implement STL baseline order book`
- **Next step:** P1.3 — read its complete spec and implement typed conformance tests for both engines.

### S-008 — 2026-12-03 — Copilot agent
- **Sub-phases:** P1.3 (DONE)
- **Did:**
  - Added 19 typed conformance tests for `BaselineOrderBook`, using the `make_book` unique-pointer factory.
  - Covered book state, price priority, crossing/FIFO, partial fills, market caps/remainders, sweeps, cancels, re-adding levels, rejection invariants and clear/reuse.
  - Moved the temporary crossing-buy test from `test_smoke.cpp` into the typed suite and registered the suite in CMake.
- **Files touched:** tests/test_conformance.cpp, tests/CMakeLists.txt, tests/test_smoke.cpp, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 4/4 passed.
  - After changes, `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 22/22 passed, including all 19 typed conformance tests, under ASan/UBSan.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** The suite currently instantiates only `BaselineOrderBook`; FastOrderBook is added to the engine list in P3.4 as planned.
- **Suggested commit message:** `test: add typed order book conformance suite`
- **Next step:** P2.1 — read its complete spec and cited decisions, then implement `ArenaAllocator`.

### S-009 — 2026-12-03 07:12 — Copilot agent
- **Sub-phases:** P2.1 (DONE)
- **Did:**
  - Implemented the 64-byte-aligned arena with rounded capacity, bump allocation, alignment handling, `create`, `allocate_array`, reset, and optional prefaulting.
  - Added eight focused allocator tests and registered them with the existing test target.
  - Updated the P2 interview notes and progress ledger.
- **Files touched:** src/memory/arena_allocator.h, tests/test_arena.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 22/22 passed.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 30/30 passed under ASan/UBSan.
  - `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** An initial compile caught an extra namespace terminator in the new test file; corrected before final verification.
- **Open issues:** none for P2.1.
- **Suggested commit message:** `feat(memory): add arena allocator`
- **Next step:** P2.2 — read its complete spec and implement `ArenaArray`.

### S-010 — 2026-12-03 07:20 — Copilot agent
- **Sub-phases:** P2.2 (DONE)
- **Did:**
  - Implemented the fixed-capacity `ArenaArray` with 64-byte-aligned arena storage, stable append pointers, sliding head, absolute indexing, and reset/reuse.
  - Added five tests covering full behavior, pointer stability, head iteration, reset reuse, and cache-line alignment.
  - Updated the P2 interview notes and progress ledger.
- **Files touched:** src/memory/arena_array.h, tests/test_arena_array.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 30/30 passed under ASan/UBSan.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 35/35 passed under ASan/UBSan.
  - `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** none for P2.2.
- **Suggested commit message:** `feat(memory): add arena-backed fixed array`
- **Next step:** P3.1 — read its complete spec and cited decisions, then implement FastOrderBook structs and level lifecycle.

### S-011 — 2026-12-03 07:29 — Copilot agent
- **Sub-phases:** P3.1 (DONE)
- **Did:**
  - Added the 32-byte `Order`, cache-line-aligned `PriceLevel`, and `FastOrderBook` structure/configuration.
  - Implemented arena-backed, explicitly nulled bid/ask level arrays; lazy level creation; sorted intrusive-list linking; and reset-on-empty unlinking.
  - Added private-access tests for sorted insertion on both sides, unlinking, and level reuse; registered the implementation and tests.
  - Updated the P3 interview notes and progress ledger.
- **Files touched:** src/core/order.h, src/core/price_level.h, src/core/fast_order_book.h, src/core/fast_order_book.cpp, src/CMakeLists.txt, tests/test_fast_order_book.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 35/35 passed under ASan/UBSan.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 37/37 passed under ASan/UBSan.
  - `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** P3.2 `submit` is declared but not implemented; `cancel`, `clear`, and book queries remain for their planned later sub-phases.
- **Suggested commit message:** `feat(core): add FastOrderBook level lifecycle`
- **Next step:** P3.2 — read its complete spec and implement `submit()` matching and resting behavior.

### S-012 — 2026-12-03 07:36 — Copilot agent
- **Sub-phases:** P3.2 (DONE)
- **Did:**
  - Implemented `FastOrderBook::submit` validation in the specified order and crossing matching for buys and sells.
  - Added FIFO maker-price trades, tombstone skipping, sliding-head advancement, counters/index updates, limit remainders, and market IOC discard.
  - Added ad-hoc tests for both sides, price priority, resting, caps, validation order, tombstones, and full-level rejection.
  - Updated the P3 interview notes and progress ledger.
- **Files touched:** src/core/fast_order_book.h, tests/test_fast_order_book.cpp, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 37/37 passed under ASan/UBSan.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 44/44 passed under ASan/UBSan.
  - `git diff --check` → passed.
- **Numbers measured:** none
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** P3.3 `cancel`, `clear`, and book queries are declared but not yet defined.
- **Suggested commit message:** `feat(core): add FastOrderBook matching and resting`
- **Next step:** P3.3 — read its complete spec and implement cancellation, queries, and clear.

### S-013 — 2026-12-03 07:41 — Copilot agent
- **Sub-phases:** P3.3 (DONE)
- **Did:**
  - Implemented O(1)-average cancellation via the order index, tombstone marking, cached depth/order updates, and unlink-on-empty.
  - Implemented best-price, depth, order-count, and level-count queries.
  - Implemented `clear()` with arena reset, pointer-array reallocation/nulling, and state reset.
  - Added tests for partial-fill cancellation, missing/repeated ids, queries, clear, and id reuse; updated P3 interview notes.
- **Files touched:** src/core/fast_order_book.cpp, tests/test_fast_order_book.cpp, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 44/44 passed under ASan/UBSan.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → build succeeded; 47/47 passed under ASan/UBSan.
  - `git diff --check` → passed.
- **Numbers measured:** none; planned comparisons are in Phase 5 after P4.2.
- **Deviations / decisions:** none
- **Problems hit:** none
- **Open issues:** none for P3.3.
- **Suggested commit message:** `feat(core): add FastOrderBook cancellation and queries`
- **Next step:** P3.4 — read the full spec, add FastOrderBook to typed conformance, then add fast-only and differential tests.

### S-014 — 2026-12-03 07:47 — Copilot agent
- **Sub-phases:** P3.4 (DONE)
- **Did:**
  - Added FastOrderBook to the typed conformance suite with the planned 64 MiB arena configuration.
  - Added focused checks for reset-on-empty, 4096-slot capacity, tombstone/FIFO behavior, and sorted active prices after randomized adds/cancels.
  - Added deterministic differential testing: 20 seeds × 20,000 operations, checking results, trades, book counts and best quotes after every operation, plus depth at every test price every 1,000 operations.
  - Updated the P3 interview notes and progress ledger.
- **Files touched:** tests/test_conformance.cpp, tests/test_fast_order_book.cpp, tests/test_fast_book.cpp, tests/test_differential.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 47/47 passed under ASan/UBSan.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 70/70 passed under ASan/UBSan.
  - `cmake --preset release && cmake --build --preset release -j && ctest --preset release` → 70/70 passed.
  - `git diff --check` → passed.
- **Numbers measured:** none; benchmarks remain scheduled for Phase 5.
- **Deviations / decisions:** none.
- **Problems hit:** none.
- **Open issues:** none for P3.4.
- **Suggested commit message:** `test: validate FastOrderBook against baseline`
- **Next step:** P4.1 — generate the 10k fixture, verify its expected checksum/trade count, then build the oracle test.

### S-015 — 2026-12-03 08:15 — Copilot agent
- **Sub-phases:** P4.1 (DONE)
- **Did:**
  - Generated and verified the 10k CSV fixture and expected JSON using the provided Python generator.
  - Added typed oracle replay coverage for BaselineOrderBook and FastOrderBook, comparing trade count, traded quantity, checksum, final best quotes, live orders, levels, and depth totals.
  - Generated the required 1m and 10m datasets under the ignored `data/` directory.
  - Updated the P4 interview notes and progress ledger.
- **Files touched:** tests/data/orders_10k.csv, tests/data/orders_10k.csv.expected.json, tests/test_oracle.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 70/70 passed under ASan/UBSan.
  - `python3 scripts/gen_orders.py --events 10000 --seed 7 --out tests/data/orders_10k.csv` → checksum `0x4d44027129025789`, 3,809 trades.
  - `mkdir -p data && python3 scripts/gen_orders.py --events 1000000 --seed 42 --out data/orders_1m.csv && python3 scripts/gen_orders.py --events 10000000 --seed 1 --out data/orders_10m.csv` → both datasets generated; files are gitignored.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 72/72 passed; both oracle engine cases passed under ASan/UBSan.
  - `cmake --preset release && cmake --build --preset release -j && ctest --preset release` → 72/72 passed; both oracle engine cases passed.
  - `git diff --check` → passed.
- **Numbers measured:** none; generated dataset oracle stats are not benchmark measurements.
- **Deviations / decisions:** none.
- **Problems hit:** Initial fixture generation failed because `tests/data/` did not exist; created the directory and reran the verified generator successfully.
- **Open issues:** none for P4.1.
- **Suggested commit message:** `test(data): add generated fixture oracle coverage`
- **Next step:** P4.2 — run the debug baseline, then implement `MappedFile` and `CsvEventParser` and switch the oracle test to `load_events`.

### S-016 — 2026-12-03 08:23 — Copilot agent
- **Sub-phases:** P4.2 (DONE)
- **Did:**
  - Added move-only `MappedFile` RAII over `open`/`fstat`/`mmap`, read-only private mappings, sequential advice, empty-file handling, and explicit system-error reporting.
  - Added a zero-copy `CsvEventParser` over `string_view`, using `from_chars` for all three event types, CRLF/no-final-newline support, and line-numbered malformed-row errors.
  - Added `load_events` with newline-count reservation; switched the typed oracle test to replay through this mapped-file path.
  - Added I/O tests for exact/empty/missing/moved mappings, parser formats and failures, and the 10k fixture; updated P4 interview notes.
- **Files touched:** src/io/mapped_file.h, src/io/mapped_file.cpp, src/io/csv_event_parser.h, src/io/csv_event_parser.cpp, src/CMakeLists.txt, tests/test_io.cpp, tests/test_oracle.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 72/72 passed.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed under ASan/UBSan, including the mmap-backed oracle for both engines.
  - `cmake --preset release && cmake --build --preset release -j && ctest --preset release` → 80/80 passed, including the mmap-backed oracle for both engines.
  - `git diff --check` → passed.
- **Numbers measured:** none.
- **Deviations / decisions:** none.
- **Problems hit:** Initial compile failed because `uintmax_t` was not declared; added `<cstdint>` and used `std::uintmax_t`, after which builds and tests passed.
- **Open issues:** none for P4.2.
- **Suggested commit message:** `feat(io): add mmap CSV event loading`
- **Next step:** P5.1 — run the debug baseline, read the full benchmark spec, then add Google Benchmark microbenchmarks.

### S-017 — 2026-12-03 08:56 — Copilot agent
- **Sub-phases:** P5.1 (DONE)
- **Did:**
  - Replaced the version smoke benchmark with `BM_AddResting`, `BM_CancelResting`, `BM_MatchSweep`, and `BM_ReplayFixture`, each templated for BaselineOrderBook and FastOrderBook.
  - Added 10,000-operation batches, untimed clear/setup, deterministic shuffled cancellation, 100-level workloads, and 256 MiB prefaulted FastOrderBook instances.
  - Added submit/cancel rejection checks and an untimed fixture preflight that detects `LevelFull`; consumed results with `DoNotOptimize` and `ClobberMemory`.
  - Updated the P5 interview notes and recorded measured Release medians in §4a.
- **Files touched:** benchmarks/bench_order_book.cpp, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed under ASan/UBSan.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed under ASan/UBSan.
  - `cmake --preset release && cmake --build --preset release -j` → configured and built successfully.
  - `./build/release/benchmarks/bench_order_book --benchmark_filter='BM_ReplayFixture' --benchmark_min_time=0.01s --benchmark_repetitions=1` → both engines returned plausible non-zero results (1.03 ms baseline, 0.49 ms fast per 10k events).
  - `./build/release/benchmarks/bench_order_book --benchmark_repetitions=5 --benchmark_report_aggregates_only=true` → all 8 workload/engine combinations reported non-zero times; medians recorded in §4a.
  - `cmake --build --preset release -j && ctest --preset release` → build succeeded; 80/80 tests passed.
  - `git diff --check` → passed.
- **Numbers measured:** see §4a (Release, five repetitions; WSL2 CPU frequency not pinned).
- **Deviations / decisions:** none.
- **Problems hit:** Initial fixture preflight paused timing before entering the benchmark iteration, producing an invalid wall-time result. Moved preflight into the first iteration's paused setup; the targeted replay check and full acceptance run then produced plausible timings.
- **Open issues:** none for P5.1.
- **Suggested commit message:** `perf(bench): add order book microbenchmarks`
- **Next step:** P5.2 — run the debug baseline, then implement `benchmarks/bench_throughput.cpp` with the planned CLI, checksums, throughput and latency reporting.

### S-018 — 2026-12-03 09:12 — Copilot agent
- **Sub-phases:** P5.2 (DONE)
- **Did:**
  - Added the standalone `bench_throughput` CLI with engine selection, run count, optional latency, and JSONL output; CSV loading and expected JSON parsing happen before measurements.
  - Added per-run throughput timing with checksum verification, median/min/max summaries, and FastOrderBook arena sizing from the expected JSON (1.5× minimum; 512 MiB fallback) with prefaulting enabled.
  - Added a separate TSC-timed replay using preallocated cycle storage, 200 ms TSC calibration, overall and event-type percentiles, and measured timer overhead reported as included.
  - Added per-engine JSON records with dataset, event count, median throughput, latency p50/p99, UTC timestamp, and CPU model.
  - Updated P5 interview notes and recorded measured throughput/latency results in §4b/§4c.
- **Files touched:** benchmarks/bench_throughput.cpp, benchmarks/CMakeLists.txt, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed under ASan/UBSan.
  - `cmake --preset release && cmake --build --preset release -j` → configured and built `bench_throughput`.
  - 10k fixture smoke with both engines, latency and JSON enabled → both throughput/latency checksums OK; two JSON lines parsed and validated.
  - Corrupted-checksum smoke on the 10k fixture → printed FAIL with actual/expected checksums and exited 1 as required.
  - `./build/release/benchmarks/bench_throughput --input data/orders_1m.csv --engine both --runs 5 --latency` → both engines passed every throughput and latency checksum; summary tables printed.
  - `./build/release/benchmarks/bench_throughput --input data/orders_10m.csv --engine both --runs 5 --latency` → both engines passed every throughput and latency checksum; summary tables printed.
  - `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed under ASan/UBSan.
  - `cmake --preset release && cmake --build --preset release -j && ctest --preset release` → 80/80 passed.
  - `git diff --check` → passed.
- **Numbers measured:** see §4b/§4c (Release; five throughput runs; WSL2 CPU frequency unpinned; TSC overhead included in latency figures).
- **Deviations / decisions:** none.
- **Problems hit:** None.
- **Open issues:** none for P5.2.
- **Suggested commit message:** `feat(bench): add throughput and latency harness`
- **Next step:** P5.3 — run the debug baseline, then implement `scripts/run_benchmarks.sh` to automate Release builds, missing dataset generation, benchmark output files, and final summary.

### S-019 — 2026-12-03 09:22 — Copilot agent
- **Sub-phases:** P5.3 (DONE)
- **Did:**
  - Added executable `scripts/run_benchmarks.sh`; it rebuilds Release, generates either dataset and expected JSON only when missing, runs ten-repetition microbenchmarks, and invokes throughput plus latency on 1M and 10M datasets.
  - Added a final summary table sourced from Google Benchmark's median CPU aggregates and the latest throughput JSONL records, including calculated speedups.
  - Ran the script; the existing datasets were reused, and the script wrote `results/micro_2026-12-03.json` and `results/throughput.jsonl`.
  - Recorded the new measured micro, throughput and latency results in §4a–§4c and updated P5 interview notes.
- **Files touched:** scripts/run_benchmarks.sh, results/micro_2026-12-03.json, results/throughput.jsonl, PROGRESS_LEDGER.md, INTERVIEW_NOTES.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed under ASan/UBSan.
  - `bash -n scripts/run_benchmarks.sh` → passed.
  - `./scripts/run_benchmarks.sh` → exited successfully; all four microbenchmarks were recorded for both engines with 10 repetitions; all 1M/10M throughput and separate latency runs passed checksums for both engines; summary table printed.
  - Result validation script → found 8 microbenchmark median aggregates and 4 latest throughput/latency JSON rows with p50/p99 values.
  - `ctest --preset release` → 80/80 passed.
  - `git diff --check` → passed.
- **Numbers measured:** see §4a–§4c (Release; ten microbenchmark repetitions, five throughput runs; WSL2 CPU frequency unpinned; TSC overhead included in latency figures).
- **Deviations / decisions:** none.
- **Problems hit:** None.
- **Open issues:** none for P5.3.
- **Suggested commit message:** `chore(bench): automate benchmark runs and record results`
- **Next step:** P6.1 — run the debug baseline, then implement the SPSC ring buffer and its TSan tests.

### S-020 — 2026-12-03 09:50 — Copilot agent
- **Sub-phases:** P6.1 (DONE)
- **Did:**
  - Added a power-of-two `SPSCRingBuffer<T, Capacity>` with one empty slot, mask indexing, cache-line-separated cursors, and acquire/release publication.
  - Added `cpu_relax()` and `pin_thread()` helpers; affinity failures return false.
  - Added tests for FIFO order, empty/full behavior, wraparound, and a two-thread transfer of 10 million sequential values.
  - Added the `tsan` preset to the CI matrix and documented the P6.1 design in interview notes.
- **Files touched:** src/concurrency/spsc_ring_buffer.h, src/concurrency/thread_utils.h, tests/test_spsc.cpp, tests/CMakeLists.txt, .github/workflows/ci.yml, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 80/80 passed.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 84/84 passed under ASan/UBSan.
  - `cmake --preset tsan && cmake --build --preset tsan -j && ctest --preset tsan` → 84/84 passed; no data races reported.
  - `git diff --check` → passed.
- **Numbers measured:** none.
- **Deviations / decisions:** none; followed D-17.
- **Problems hit:** None.
- **Open issues:** none for P6.1.
- **Suggested commit message:** `feat(concurrency): add tested SPSC ring buffer`
- **Next step:** P6.2 — run the Debug baseline, then add and benchmark the SPSC throughput workload in Release.

### S-021 — 2026-12-03 09:56 — Copilot agent
- **Sub-phases:** P6.2 (DONE)
- **Did:**
  - Added `bench_ring_buffer` with a two-thread 1M-`OrderEvent`/iteration throughput benchmark and a same-thread push/pop comparison.
  - Heap-allocated the 64K-slot ring, used `cpu_relax()` while full/empty, verified the consumed ID sum, and enabled real-time timing so consumer work is included.
  - Recorded both median throughput results and run conditions in §4d.
- **Files touched:** benchmarks/bench_ring_buffer.cpp, benchmarks/CMakeLists.txt, src/concurrency/spsc_ring_buffer.h, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 84/84 passed.
  - `cmake --preset release && cmake --build --preset release -j` → succeeded.
  - `./build/release/benchmarks/bench_ring_buffer --benchmark_min_time=0.2s --benchmark_repetitions=5 --benchmark_report_aggregates_only=true` → both benchmarks completed; median results recorded in §4d.
- **Numbers measured:** threaded 12.9576M events/s; same-thread 125.462M events/s (Release, WSL2, CPU frequency unpinned).
- **Deviations / decisions:** none; followed D-17.
- **Problems hit:** Initial Release build warned that the uninitialized backing array might be read; value-initialized the slots, rebuilt without the warning, and reran the benchmark for the recorded results.
- **Open issues:** none for P6.2.
- **Suggested commit message:** `perf(concurrency): benchmark SPSC ring throughput`
- **Next step:** P6.3 — run the Debug baseline, then implement the CSV reader, engine, and trade consumer pipeline with CLI and checksum validation.

### S-022 — 2026-12-03 10:07 — Copilot agent
- **Sub-phases:** P6.3 (DONE)
- **Did:**
  - Added `run_pipeline` with a reader thread (mmap + CSV parser), single-threaded engine, and checksum consumer connected by the planned SPSC rings.
  - Added End-event and zero-quantity trade sentinels, cooperative stop/error propagation, optional one-CPU-per-thread pinning, and elapsed/events-per-second statistics.
  - Replaced the version-only executable with `--input`, `--engine`, `--mode`, and optional `--pin` CLI handling. Single mode times load/parse and replay separately; both modes check an adjacent expected JSON checksum when present.
  - Added fixture oracle tests for both engines and a reader-failure propagation test; expanded P6 interview notes.
  - Recorded the 10M Release CLI measurements in §4d.
- **Files touched:** src/pipeline/pipeline.h, src/pipeline/pipeline.cpp, src/main.cpp, src/CMakeLists.txt, tests/test_pipeline.cpp, tests/CMakeLists.txt, INTERVIEW_NOTES.md, PROGRESS_LEDGER.md
- **Verification run:**
  - Starting baseline `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 84/84 passed.
  - Final `cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug` → 87/87 passed under ASan/UBSan.
  - `cmake --preset tsan && cmake --build --preset tsan -j && ctest --preset tsan` → 87/87 passed; no data races reported.
  - `cmake --preset release && cmake --build --preset release -j` plus the 10M `--mode single` and `--mode pipeline` commands → both reported checksum OK.
  - Temporary mismatched-expected-checksum CLI smoke → printed FAIL and exited 1.
  - `git diff --check` → passed.
- **Numbers measured:** see §4d (Release, WSL2, no thread pinning; the single and pipeline timing windows differ).
- **Deviations / decisions:** none; followed D-18.
- **Problems hit:** None.
- **Open issues:** none for P6.3.
- **Suggested commit message:** `feat(pipeline): add threaded replay CLI`
- **Next step:** P7.1 — run the Debug baseline, then profile both engines with cachegrind because `perf` is unavailable on this host.
