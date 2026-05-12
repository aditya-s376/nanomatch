#include "core/baseline_order_book.h"

#include <cassert>

namespace nm {
bool BaselineOrderBook::cancel(OrderId id) {
    const auto indexed = index_.find(id);
    if (indexed == index_.end()) {
        return false;
    }

    const auto [side, price] = indexed->second;
    const auto erase_order = [id, price](auto& levels) {
        auto level = levels.find(price);
        assert(level != levels.end());
        const auto order = std::find_if(level->second.begin(), level->second.end(),
                                        [id](const RestingOrder& resting) { return resting.id == id; });
        assert(order != level->second.end());
        level->second.erase(order);
        if (level->second.empty()) {
            levels.erase(level);
        }
    };

    if (side == Side::Buy) {
        erase_order(bids_);
    } else {
        erase_order(asks_);
    }
    index_.erase(indexed);
    return true;
}

void BaselineOrderBook::clear() {
    bids_.clear();
    asks_.clear();
    index_.clear();
}

std::optional<Price> BaselineOrderBook::best_bid() const {
    if (bids_.empty()) {
        return std::nullopt;
    }
    return bids_.begin()->first;
}

std::optional<Price> BaselineOrderBook::best_ask() const {
    if (asks_.empty()) {
        return std::nullopt;
    }
    return asks_.begin()->first;
}

uint64_t BaselineOrderBook::depth_at(Side side, Price price) const {
    const auto depth = [price](const auto& levels) {
        const auto level = levels.find(price);
        if (level == levels.end()) {
            return uint64_t{0};
        }

        uint64_t total = 0;
        for (const auto& order : level->second) {
            total += order.qty;
        }
        return total;
    };

    return side == Side::Buy ? depth(bids_) : depth(asks_);
}

std::size_t BaselineOrderBook::order_count() const {
    return index_.size();
}

std::size_t BaselineOrderBook::level_count(Side side) const {
    return side == Side::Buy ? bids_.size() : asks_.size();
}
}  // namespace nm
