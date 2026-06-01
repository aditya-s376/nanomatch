#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>

#include "core/price_level.h"
#include "core/types.h"
#include "memory/arena_allocator.h"

namespace nm {

struct FastBookConfig {
    std::size_t arena_bytes = 256ull << 20;
    bool prefault = false;
};

struct FastOrderBookTestAccess;

class FastOrderBook {
public:
    explicit FastOrderBook(FastBookConfig cfg = {});

    template <class Sink>
    SubmitResult submit(const OrderRequest& r, Sink&& on_trade);

    bool cancel(OrderId id);
    void clear();
    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;
    uint64_t depth_at(Side s, Price p) const;
    std::size_t order_count() const;
    std::size_t level_count(Side s) const;

    uint32_t level_slots_used(Side s, Price p) const;
    std::vector<Price> active_prices(Side s) const;

private:
    PriceLevel* get_or_create(Side side, Price price);
    void link(Side side, PriceLevel* level);
    void unlink(Side side, PriceLevel* level);

    friend struct FastOrderBookTestAccess;

    ArenaAllocator arena_;
    PriceLevel** bid_levels_ = nullptr;
    PriceLevel** ask_levels_ = nullptr;
    PriceLevel* best_bid_ = nullptr;
    PriceLevel* best_ask_ = nullptr;
    std::unordered_map<OrderId, Order*> order_index_;
    uint64_t next_seq_ = 0;
    std::size_t live_orders_ = 0;
    std::size_t bid_level_count_ = 0;
    std::size_t ask_level_count_ = 0;
};

template <class Sink>
SubmitResult FastOrderBook::submit(const OrderRequest& r, Sink&& on_trade) {
    if (r.qty == 0) {
        return {0, 0, RejectReason::ZeroQty};
    }
    if (r.price <= 0 || r.price >= MAX_PRICE_TICKS) {
        return {0, 0, RejectReason::InvalidPrice};
    }
    if (order_index_.contains(r.id)) {
        return {0, 0, RejectReason::DuplicateId};
    }

    Qty remaining = r.qty;
    PriceLevel* level = r.side == Side::Buy ? best_ask_ : best_bid_;
    while (remaining > 0 && level != nullptr &&
           (r.side == Side::Buy ? level->price <= r.price
                                : level->price >= r.price)) {
        std::uint32_t i = level->orders.head();
        const std::uint32_t size = level->orders.size();
        while (remaining > 0 && i < size) {
            Order& resting = level->orders[i];
            if (!resting.is_active) {
                ++i;
                continue;
            }

            const Qty fill = std::min(remaining, resting.qty);
            if (r.side == Side::Buy) {
                on_trade(Trade{r.id, resting.id, level->price, fill});
            } else {
                on_trade(Trade{resting.id, r.id, level->price, fill});
            }
            resting.qty -= fill;
            remaining -= fill;
            level->total_qty -= fill;
            if (resting.qty == 0) {
                resting.is_active = false;
                --level->active_count;
                --live_orders_;
                order_index_.erase(resting.id);
                ++i;
            }
        }

        while (i < size && !level->orders[i].is_active) {
            ++i;
        }
        level->orders.set_head(i);

        PriceLevel* next = level->next_active;
        if (level->active_count == 0) {
            unlink(opposite(r.side), level);
        }
        level = next;
    }

    const Qty filled = r.qty - remaining;
    if (r.type == OrderType::Limit && remaining > 0) {
        PriceLevel* resting_level = get_or_create(r.side, r.price);
        const Order order{r.id, r.price, next_seq_++, remaining, r.side, true};
        Order* resting = resting_level->orders.push_back(order);
        if (resting == nullptr) {
            return {filled, 0, RejectReason::LevelFull};
        }
        ++resting_level->active_count;
        resting_level->total_qty += remaining;
        if (!resting_level->linked) {
            link(r.side, resting_level);
        }
        order_index_.emplace(r.id, resting);
        ++live_orders_;
        return {filled, remaining, RejectReason::None};
    }

    return {filled, 0, RejectReason::None};
}

}  // namespace nm
