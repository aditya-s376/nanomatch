# NanoMatch — Interview Notes ("explain it back")

> Filled in by the agent that completes each sub-phase, written **for the owner**, who must be able to explain every line
> in an interview. Plain language, short. Every section has the same four parts:
> **What was built** · **Why this way** (with the alternative rejected) · **Trade-offs / limits** · **Likely questions → answers**.
> Seed questions are listed. Answer them, and add any others you can think of.

---

## P0 — Toolchain
*What / Why / Trade-offs:* P0.1 identified the machine as Ubuntu 26.04.1 on WSL2, with an Intel Core i5-13420H and 12 logical CPUs. The owner reports g++ 15.2.0, CMake 4.2.3 and Valgrind 3.26.0 installed. `perf` is unavailable, so hardware-counter capability is not established; cachegrind is the planned fallback. P0.2 added CMake presets for Debug+ASan/UBSan, Release, TSan and CI; GoogleTest and Google Benchmark are fetched at configure time. The smoke executable and test confirm the scaffold links and runs before engine work begins. P0.3 adds GitHub Actions on push and pull request, testing the `ci` and `release` presets on Ubuntu 24.04; release CI disables benchmark targets.
- Q: Why CMake presets and FetchContent instead of system packages?
- Q: What do ASan, UBSan and TSan each catch? Why can't ASan and TSan run in the same build?
- Q: Why must benchmarks use Release with `-O3 -march=native`? What does `-march=native` cost you in portability?

## P1 — Types, concept, STL baseline
*What / Why / Trade-offs:* P1.1 defines integer-tick prices and the common order, trade, result and event types. `OrderBookLike` checks the engine interface at compile time, avoiding virtual dispatch; `apply` centralizes event-to-engine routing. `TradeChecksum` mixes trade fields with 64-bit FNV arithmetic and its known vector is checked by a test. `TradeRecorder` is a test-only vector sink. P1.2 adds the straightforward STL reference: ordered maps find best prices, deques preserve FIFO, and an id-to-(side, price) hash map locates cancels. Cancel then scans its price-level deque; depth queries also sum that deque, making this a correctness-oriented baseline rather than the optimized engine. P1.3 adds 19 typed behavioral checks for the baseline, including price priority, FIFO, partial fills, IOC caps, cancellation, re-adding emptied levels, rejection invariants and clear/reuse. The suite uses a heap-allocated factory so the same tests can later run on the large FastOrderBook.
- Q: Why integer ticks instead of `double`?
- Q: What is a C++20 concept, and why use it instead of a virtual base class here?
- Q: Why is the callback a template parameter instead of `std::function`?
- Q: Walk me through price-time priority. Who trades first, and at what price?
- Q: Why is the baseline `std::map<Price, std::deque>`? Big-O of add / cancel / match in the baseline?
- Q: What's the difference between a limit order and your market (IOC) order?

## P2 — Arena allocator and ArenaArray
*What / Why / Trade-offs:* P2.1 adds a 64-byte-aligned, fixed-capacity arena. Its bump pointer rounds each allocation to the requested power-of-two alignment, checks capacity before advancing, and can reset in O(1); capacity is rounded to a multiple of 64 for `aligned_alloc`. Optional prefaulting touches and zeroes the whole arena at construction so later allocations do not fault in untouched pages. `create<T>` uses placement new and only accepts trivially destructible objects because reset and destruction do not run per-object destructors. P2.2 adds a fixed-capacity `ArenaArray`: `size_` tracks the append position while `head_` advances the readable range without moving elements. A full push returns `nullptr`, and pointers to existing slots remain stable until reset. Compared with a resizable vector, the array avoids reallocations and preserves raw pointers, at the cost of a hard capacity limit. Arena storage is reserved up front and cannot be individually reclaimed.
- Q: What does `malloc` do internally that makes it slow or unpredictable?
- Q: Explain the alignment math `(off + a - 1) & ~(a - 1)`. Why must `a` be a power of two?
- Q: Why 64-byte alignment? What is a cache line?
- Q: What is a page fault, and why does prefaulting the arena matter?
- Q: You can't free individual objects. How does the engine live with that?

## P3 — FastOrderBook
*What / Why / Trade-offs:* P3.1 defines a 32-byte `Order` and a cache-line-aligned `PriceLevel` that owns its fixed `ArenaArray`. `FastOrderBook` allocates separate flat price-pointer arrays for bids and asks from the arena and explicitly initializes every slot to null. The first use of a (side, price) allocates its `PriceLevel` and order slots; the level object stays in the price array permanently, while an empty level is unlinked and its order array reset for reuse. Active levels form an intrusive list from best to worse, so traversal skips empty prices. Linking a newly used level scans the flat array toward the nearest better active level; it is not O(1), as D-6 notes. P3.2 implements `submit`: validate quantity, price and duplicate id; walk crossing active levels in price priority and orders in FIFO order; emit trades at the maker price; mark filled orders inactive and advance the sliding head; then rest any limit remainder in its own level. Market remainders are discarded. P3.3 adds O(1)-average cancellation through the id-to-`Order*` index, updates depth/order counters and unlinks emptied levels. Best-price and depth queries use the level heads and cached quantities; `clear()` resets the arena and reinitializes the pointer arrays for reuse. P3.4 runs all 19 shared behavioral tests against both engines and adds fast-only edge cases. A seeded differential test executes 20 independent 20,000-operation streams, comparing each operation's result, emitted trades and book state; it also checks every price's depth every 1,000 operations. Trade events are checked incrementally after each operation (the already-verified prefix plus the new suffix), preserving whole-history equivalence without rescanning all previous trades on every iteration.
- Q: Draw the memory layout: price array → PriceLevel → ArenaArray → Order. How big is an Order, and why 32 bytes?
- Q: Why tombstones instead of erase? What is the cost? How does the sliding head fix it?
- Q: Why both a flat array *and* a linked list? What is each one for?
- Q: Is insert really O(1)? (Honest answer: an existing level is O(1); a new level scans to its neighbour, O(distance). R2 fixes it with a bitmap.)
- Q: Why does `cancel` stay O(1)? What happens to the pointer when the level resets?
- Q: What happens when a level hits 4096 orders?
- Q: How did you prove the fast engine is correct? (Differential test + oracle + sanitizers.)
- Q: Why compare only newly emitted trades during each differential step? (The previously checked prefix remains equal; checking each new suffix and the vector lengths inductively guarantees the full histories remain identical.)

## P4 — Data and mmap
*What / Why / Trade-offs:* P4.1 adds a deterministic 10k event fixture from the supplied Python generator and replays it through both order books. The independent Python matcher's expected trade count, traded quantity, word-wise FNV checksum, best quotes, live orders, levels and depth totals provide an end-to-end correctness check beyond comparing the two C++ engines. P4.2 maps CSV files read-only with RAII and parses each line as `string_view` fields using `from_chars`, avoiding per-field copies. `load_events` owns the resulting vector while the oracle test now exercises the mmap path; malformed records report their line number.
- Q: What does `mmap` do? `read()` vs `mmap()`: how many copies, which syscalls?
- Q: What do `MAP_PRIVATE` and `MADV_SEQUENTIAL` do?
- Q: Why `std::from_chars` instead of `std::stoi` / `atoi`?
- Q: How does the Python oracle make the tests trustworthy?

## P5 — Benchmarks
*What / Why / Trade-offs:* P5.1 adds four Google Benchmark workloads for both engines: resting adds across 100 levels per side, shuffled cancellation, a market-buy sweep that drains 10,000 resting asks, and replay of the generated 10k CSV fixture. Each iteration clears one heap-allocated book, performs setup outside the timed section, and times a 10,000-operation batch; the FastOrderBook uses a 256 MiB prefaulted arena. Inputs and results are checked to keep reject paths out of the measurements, including a fixture preflight for `LevelFull`; `DoNotOptimize` and `ClobberMemory` keep the work observable. Release medians from this run are in the ledger's §4a. P5.2 adds a standalone fixed-dataset throughput and latency harness: it excludes CSV loading and book construction from throughput timing, checks each replay against the generated checksum, and measures latency separately with TSC cycles calibrated against `steady_clock`. Percentiles are reported overall and by event type, with back-to-back TSC overhead measured and left included. P5.2 ran 1M- and 10M-event datasets for both engines; the measured throughput, percentiles and conditions are in the ledger's §4b/§4c. P5.3 adds `scripts/run_benchmarks.sh`, which refreshes Release, generates missing datasets, saves ten-repetition microbenchmark JSON and appends throughput/latency JSONL, then prints a summary from those results. The actual S-019 measurements are in §4a–§4c. On this WSL2 host, throughput favored FastOrderBook, but the MatchSweep microbenchmark did not; CPU frequency was not pinned and run variation/outlier latency is material, so treat these as machine-specific comparisons, not portable performance claims.
- Q: Throughput vs latency: why report both? What are p50 and p99, and why do HFT firms care about p99?
- Q: What does `benchmark::DoNotOptimize` do? What happens without it?
- Q: How did you measure per-event latency? What is `rdtsc`? What is its overhead, and is it included?
- Q: What makes your numbers noisy on WSL2, and what did you do about it?
- Q: Final numbers: baseline vs fast (quote the ledger).

## P6 — Lock-free pipeline
*What / Why / Trade-offs:* P6.1 adds a fixed-capacity SPSC ring whose power-of-two capacity allows mask-based index wraparound. It leaves one slot unused to distinguish full from empty. Each thread updates only its own cursor with relaxed ordering; release/acquire on the opposite cursor publishes written elements and prevents a slot from being reused before its value is read. Cache-line alignment separates producer and consumer cursors to reduce false sharing. Tests cover FIFO, empty/full behavior, repeated wraparound and a 10-million-value two-thread transfer; CI also runs the test suite with ThreadSanitizer. P6.2 measures one million `OrderEvent`s per iteration using a 64K-slot heap-allocated ring, with a producer and consumer thread; real-time measurement includes both threads. A same-thread push/pop comparison isolates queue operation cost without inter-thread handoff, and both paths verify the consumed event-id total. P6.3 connects mmap/CSV reading, the single-threaded order book, and a trade-checksum consumer with two SPSC queues. End-of-stream is forwarded as a zero-quantity trade sentinel; worker exceptions trigger cooperative shutdown and are rethrown after joining. The CLI supports single or pipeline mode, either engine, optional three-thread pinning, and expected-checksum checks. On the 10M fast run, both modes matched checksum `0x5424ac7363cb1a31`; single-mode load/parse and replay were 1366.553/452.026 ms, while pipeline elapsed was 1546.280 ms. These timings use different windows: pipeline begins at the first event push and excludes initial file mapping, so they are not a direct apples-to-apples comparison. This makes the queue concurrent, not the order book: matching remains single-threaded.
- Q: What does "lock-free" mean? Why is SPSC easy compared with MPMC?
- Q: Explain acquire/release on the head and tail. What breaks with `relaxed` everywhere?
- Q: What is false sharing, and how does `alignas(64)` prevent it?
- Q: Why a power-of-two capacity? Why is one slot left empty?
- Q: How does the pipeline shut down cleanly?
- Q: Is the matching engine itself lock-free? (Honest answer: it's single-threaded, so there are no locks to avoid. "Lock-free" describes the queues between threads.)

## P7 — Profiling and results
*What / Why / Trade-offs:* _(fill)_
- Q: How did you measure cache misses? Simulated (cachegrind) vs hardware counters (perf): what's the difference?
- Q: What did the call graph show for baseline vs fast?
- Q: If you had another week, what would you optimise next, and how would you know it helped?

---

## Final resume bullets (drafted in P7.3 from measured numbers only)
_(fill)_
