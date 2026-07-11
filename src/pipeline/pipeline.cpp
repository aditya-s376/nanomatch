#include "pipeline/pipeline.h"

#include <atomic>
#include <chrono>
#include <cstddef>
#include <exception>
#include <memory>
#include <stdexcept>
#include <thread>
#include <type_traits>

#include "concurrency/spsc_ring_buffer.h"
#include "concurrency/thread_utils.h"
#include "core/baseline_order_book.h"
#include "core/fast_order_book.h"
#include "core/replay.h"
#include "core/trade_checksum.h"
#include "io/csv_event_parser.h"
#include "io/mapped_file.h"

namespace nm {
namespace {
constexpr std::size_t kRingCapacity = 1 << 16;
constexpr std::int64_t kNoTimestamp = -1;
using EventRing = SPSCRingBuffer<OrderEvent, kRingCapacity>;
using TradeRing = SPSCRingBuffer<Trade, kRingCapacity>;
using Clock = std::chrono::steady_clock;

std::int64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               Clock::now().time_since_epoch())
        .count();
}

template <class Book>
std::unique_ptr<Book> make_book() {
    if constexpr (std::is_same_v<Book, FastOrderBook>) {
        return std::make_unique<Book>(
            FastBookConfig{.arena_bytes = 256ull << 20, .prefault = false});
    } else {
        return std::make_unique<Book>();
    }
}

template <class Book>
PipelineStats run_pipeline_for(const std::string& csv_path,
                               std::span<const int> pin_cpus) {
    auto event_ring = std::make_unique<EventRing>();
    auto trade_ring = std::make_unique<TradeRing>();
    std::atomic<bool> stop_requested{false};
    std::atomic<std::int64_t> first_push_ns{kNoTimestamp};
    std::uint64_t event_count = 0;
    TradeChecksum checksum;
    std::int64_t finish_ns = kNoTimestamp;
    std::exception_ptr reader_error;
    std::exception_ptr engine_error;
    std::exception_ptr consumer_error;

    auto reader_work = [&] {
        try {
            MappedFile mapped(csv_path);
            CsvEventParser parser(mapped.view());
            bool first_push = true;
            auto push_event = [&](const OrderEvent& event) {
                if (first_push) {
                    first_push_ns.store(now_ns(), std::memory_order_release);
                    first_push = false;
                }
                while (!stop_requested.load(std::memory_order_acquire)) {
                    if (event_ring->try_push(event)) {
                        return true;
                    }
                    cpu_relax();
                }
                return false;
            };

            OrderEvent event{};
            while (parser.next(event)) {
                if (!push_event(event)) {
                    return;
                }
                ++event_count;
            }

            OrderEvent end{};
            end.type = EventType::End;
            push_event(end);
        } catch (const std::exception&) {
            reader_error = std::current_exception();
            stop_requested.store(true, std::memory_order_release);
        }
    };

    auto engine_work = [&] {
        try {
            auto book = make_book<Book>();
            auto push_trade = [&](const Trade& trade) {
                while (!stop_requested.load(std::memory_order_acquire)) {
                    if (trade_ring->try_push(trade)) {
                        return;
                    }
                    cpu_relax();
                }
            };

            OrderEvent event{};
            while (!stop_requested.load(std::memory_order_acquire)) {
                if (!event_ring->try_pop(event)) {
                    cpu_relax();
                    continue;
                }
                if (event.type == EventType::End) {
                    push_trade(Trade{0, 0, 0, 0});
                    return;
                }
                apply(*book, event, push_trade);
            }
        } catch (const std::exception&) {
            engine_error = std::current_exception();
            stop_requested.store(true, std::memory_order_release);
        }
    };

    auto consumer_work = [&] {
        try {
            Trade trade{};
            while (!stop_requested.load(std::memory_order_acquire)) {
                if (!trade_ring->try_pop(trade)) {
                    cpu_relax();
                    continue;
                }
                if (trade.qty == 0) {
                    finish_ns = now_ns();
                    return;
                }
                checksum(trade);
            }
        } catch (const std::exception&) {
            consumer_error = std::current_exception();
            stop_requested.store(true, std::memory_order_release);
        }
    };

    std::thread reader_thread;
    std::thread engine_thread;
    std::thread consumer_thread;
    auto join_threads = [&] {
        if (reader_thread.joinable()) {
            reader_thread.join();
        }
        if (engine_thread.joinable()) {
            engine_thread.join();
        }
        if (consumer_thread.joinable()) {
            consumer_thread.join();
        }
    };

    try {
        reader_thread = std::thread(reader_work);
        if (!pin_cpus.empty() && !pin_thread(reader_thread, pin_cpus[0])) {
            throw std::runtime_error("could not pin reader thread");
        }
        engine_thread = std::thread(engine_work);
        if (!pin_cpus.empty() && !pin_thread(engine_thread, pin_cpus[1])) {
            throw std::runtime_error("could not pin engine thread");
        }
        consumer_thread = std::thread(consumer_work);
        if (!pin_cpus.empty() && !pin_thread(consumer_thread, pin_cpus[2])) {
            throw std::runtime_error("could not pin consumer thread");
        }
    } catch (const std::exception&) {
        stop_requested.store(true, std::memory_order_release);
        join_threads();
        throw;
    }
    join_threads();

    if (reader_error) {
        std::rethrow_exception(reader_error);
    }
    if (engine_error) {
        std::rethrow_exception(engine_error);
    }
    if (consumer_error) {
        std::rethrow_exception(consumer_error);
    }

    const std::int64_t start_ns =
        first_push_ns.load(std::memory_order_acquire);
    if (start_ns == kNoTimestamp || finish_ns == kNoTimestamp) {
        throw std::runtime_error("pipeline did not complete its sentinel handoff");
    }
    const std::int64_t elapsed_ns = finish_ns - start_ns;
    if (elapsed_ns <= 0) {
        throw std::runtime_error("pipeline elapsed time was not positive");
    }

    return {
        .events = event_count,
        .trades = checksum.trades,
        .traded_qty = checksum.qty,
        .checksum = checksum.h,
        .elapsed_ns = elapsed_ns,
        .events_per_second =
            static_cast<double>(event_count) * 1'000'000'000.0 / elapsed_ns,
    };
}
}  // namespace

PipelineStats run_pipeline(const std::string& csv_path, EngineKind engine,
                           std::span<const int> pin_cpus) {
    if (!pin_cpus.empty() && pin_cpus.size() != 3) {
        throw std::invalid_argument("pipeline pinning requires one CPU per thread");
    }
    switch (engine) {
        case EngineKind::Baseline:
            return run_pipeline_for<BaselineOrderBook>(csv_path, pin_cpus);
        case EngineKind::Fast:
            return run_pipeline_for<FastOrderBook>(csv_path, pin_cpus);
    }
    throw std::invalid_argument("unknown order book engine");
}
}  // namespace nm
