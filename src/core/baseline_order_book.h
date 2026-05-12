#pragma once

#include <algorithm>
#include <deque>
#include <functional>
#include <map>
#include <unordered_map>
#include <utility>

#include "core/book_concept.h"
#include "core/types.h"

namespace nm {
class BaselineOrderBook {
public:
    template <class Sink>
    SubmitResult submit(const OrderRequest& request, Sink&& on_trade) {
        SubmitResult result;
        if (request.qty == 0) {
            result.reject = RejectReason::ZeroQty;
            return result;
        }
        if (request.price <= 0 || request.price >= MAX_PRICE_TICKS) {
            result.reject = RejectReason::InvalidPrice;
            return result;
        }
        if (index_.contains(request.id)) {
            result.reject = RejectReason::DuplicateId;
            return result;
        }

        Qty remaining = request.qty;
        if (request.side == Side::Buy) {
            match_levels(asks_, request, remaining, on_trade,
                         [&request](Price price) { return price <= request.price; });
        } else {
            match_levels(bids_, request, remaining, on_trade,
                         [&request](Price price) { return price >= request.price; });
        }

        result.filled = request.qty - remaining;
        if (request.type == OrderType::Limit && remaining > 0) {
            if (request.side == Side::Buy) {
                bids_[request.price].push_back({request.id, remaining});
            } else {
                asks_[request.price].push_back({request.id, remaining});
            }
            index_.emplace(request.id, std::pair{request.side, request.price});
            result.rested = remaining;
        }
        return result;
    }

    bool cancel(OrderId id);
    void clear();
    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;
    uint64_t depth_at(Side side, Price price) const;
    std::size_t order_count() const;
    std::size_t level_count(Side side) const;

private:
    struct RestingOrder {
        OrderId id;
        Qty qty;
    };

    using BidLevels = std::map<Price, std::deque<RestingOrder>, std::greater<Price>>;
    using AskLevels = std::map<Price, std::deque<RestingOrder>>;

    template <class Levels, class Sink, class Crosses>
    void match_levels(Levels& levels, const OrderRequest& incoming, Qty& remaining,
                      Sink& on_trade, Crosses crosses) {
        auto level = levels.begin();
        while (level != levels.end() && remaining > 0 && crosses(level->first)) {
            auto& orders = level->second;
            while (!orders.empty() && remaining > 0) {
                auto& resting = orders.front();
                const Qty fill = std::min(remaining, resting.qty);
                const Trade trade = incoming.side == Side::Buy
                    ? Trade{incoming.id, resting.id, level->first, fill}
                    : Trade{resting.id, incoming.id, level->first, fill};
                on_trade(trade);

                remaining -= fill;
                resting.qty -= fill;
                if (resting.qty == 0) {
                    index_.erase(resting.id);
                    orders.pop_front();
                }
            }

            if (orders.empty()) {
                level = levels.erase(level);
            } else {
                break;
            }
        }
    }

    BidLevels bids_;
    AskLevels asks_;
    std::unordered_map<OrderId, std::pair<Side, Price>> index_;
};

static_assert(OrderBookLike<BaselineOrderBook>);
}  // namespace nm
