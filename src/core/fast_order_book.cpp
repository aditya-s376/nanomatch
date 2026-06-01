#include "core/fast_order_book.h"

#include <algorithm>
#include <cassert>

namespace nm {

FastOrderBook::FastOrderBook(FastBookConfig cfg)
    : arena_(cfg.arena_bytes, cfg.prefault) {
    bid_levels_ = arena_.allocate_array<PriceLevel*>(MAX_PRICE_TICKS);
    ask_levels_ = arena_.allocate_array<PriceLevel*>(MAX_PRICE_TICKS);
    std::fill_n(bid_levels_, MAX_PRICE_TICKS, nullptr);
    std::fill_n(ask_levels_, MAX_PRICE_TICKS, nullptr);
    order_index_.reserve(1 << 16);
}

PriceLevel* FastOrderBook::get_or_create(Side side, Price price) {
    assert(price > 0 && price < MAX_PRICE_TICKS);
    PriceLevel** side_levels =
        side == Side::Buy ? bid_levels_ : ask_levels_;
    PriceLevel*& level = side_levels[price];
    if (level == nullptr) {
        PriceLevel* created = arena_.create<PriceLevel>();
        created->price = price;
        created->orders.init(arena_, LEVEL_CAPACITY);
        level = created;
    }
    return level;
}

void FastOrderBook::link(Side side, PriceLevel* level) {
    if (level->linked) {
        return;
    }

    PriceLevel*& head = side == Side::Buy ? best_bid_ : best_ask_;
    std::size_t& count =
        side == Side::Buy ? bid_level_count_ : ask_level_count_;
    const bool is_better =
        head != nullptr &&
        (side == Side::Buy ? level->price > head->price
                           : level->price < head->price);

    if (head == nullptr || is_better) {
        level->next_active = head;
        if (head != nullptr) {
            head->prev_active = level;
        }
        head = level;
    } else {
        PriceLevel* neighbour = nullptr;
        if (side == Side::Sell) {
            for (Price candidate_price = level->price - 1;
                 candidate_price >= head->price; --candidate_price) {
                PriceLevel* candidate = ask_levels_[candidate_price];
                if (candidate != nullptr && candidate->linked) {
                    neighbour = candidate;
                    break;
                }
            }
        } else {
            for (Price candidate_price = level->price + 1;
                 candidate_price <= head->price; ++candidate_price) {
                PriceLevel* candidate = bid_levels_[candidate_price];
                if (candidate != nullptr && candidate->linked) {
                    neighbour = candidate;
                    break;
                }
            }
        }

        assert(neighbour != nullptr);
        level->prev_active = neighbour;
        level->next_active = neighbour->next_active;
        if (neighbour->next_active != nullptr) {
            neighbour->next_active->prev_active = level;
        }
        neighbour->next_active = level;
    }

    level->linked = true;
    ++count;
}

void FastOrderBook::unlink(Side side, PriceLevel* level) {
    assert(level->linked);
    assert(level->active_count == 0);

    PriceLevel*& head = side == Side::Buy ? best_bid_ : best_ask_;
    std::size_t& count =
        side == Side::Buy ? bid_level_count_ : ask_level_count_;
    if (level->prev_active != nullptr) {
        level->prev_active->next_active = level->next_active;
    } else {
        head = level->next_active;
    }
    if (level->next_active != nullptr) {
        level->next_active->prev_active = level->prev_active;
    }

    level->next_active = nullptr;
    level->prev_active = nullptr;
    level->linked = false;
    level->orders.reset();
    --count;
}

bool FastOrderBook::cancel(OrderId id) {
    const auto indexed = order_index_.find(id);
    if (indexed == order_index_.end()) {
        return false;
    }

    Order* order = indexed->second;
    PriceLevel** side_levels =
        order->side == Side::Buy ? bid_levels_ : ask_levels_;
    PriceLevel* level = side_levels[order->price];
    order->is_active = false;
    level->total_qty -= order->qty;
    --level->active_count;
    --live_orders_;
    order_index_.erase(indexed);
    if (level->active_count == 0) {
        unlink(order->side, level);
    }
    return true;
}

void FastOrderBook::clear() {
    arena_.reset();
    bid_levels_ = arena_.allocate_array<PriceLevel*>(MAX_PRICE_TICKS);
    ask_levels_ = arena_.allocate_array<PriceLevel*>(MAX_PRICE_TICKS);
    std::fill_n(bid_levels_, MAX_PRICE_TICKS, nullptr);
    std::fill_n(ask_levels_, MAX_PRICE_TICKS, nullptr);
    best_bid_ = nullptr;
    best_ask_ = nullptr;
    next_seq_ = 0;
    live_orders_ = 0;
    bid_level_count_ = 0;
    ask_level_count_ = 0;
    order_index_.clear();
}

std::optional<Price> FastOrderBook::best_bid() const {
    if (best_bid_ == nullptr) {
        return std::nullopt;
    }
    return best_bid_->price;
}

std::optional<Price> FastOrderBook::best_ask() const {
    if (best_ask_ == nullptr) {
        return std::nullopt;
    }
    return best_ask_->price;
}

uint64_t FastOrderBook::depth_at(Side side, Price price) const {
    if (price <= 0 || price >= MAX_PRICE_TICKS) {
        return 0;
    }
    const PriceLevel* level =
        side == Side::Buy ? bid_levels_[price] : ask_levels_[price];
    return level != nullptr && level->linked ? level->total_qty : 0;
}

std::size_t FastOrderBook::order_count() const {
    return live_orders_;
}

std::size_t FastOrderBook::level_count(Side side) const {
    return side == Side::Buy ? bid_level_count_ : ask_level_count_;
}

uint32_t FastOrderBook::level_slots_used(Side side, Price price) const {
    if (price <= 0 || price >= MAX_PRICE_TICKS) {
        return 0;
    }
    const PriceLevel* level =
        side == Side::Buy ? bid_levels_[price] : ask_levels_[price];
    return level == nullptr ? 0 : level->orders.size();
}

std::vector<Price> FastOrderBook::active_prices(Side side) const {
    std::vector<Price> prices;
    const PriceLevel* level =
        side == Side::Buy ? best_bid_ : best_ask_;
    while (level != nullptr) {
        prices.push_back(level->price);
        level = level->next_active;
    }
    return prices;
}

}  // namespace nm
