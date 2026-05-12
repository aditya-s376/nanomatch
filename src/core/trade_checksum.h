#pragma once

#include <cstdint>

#include "core/types.h"

namespace nm {
struct TradeChecksum {
    uint64_t h = 0xcbf29ce484222325ULL;
    uint64_t trades = 0;
    uint64_t qty = 0;

    void mix(uint64_t v) noexcept { h = (h ^ v) * 0x100000001b3ULL; }

    void operator()(const Trade& t) noexcept {
        mix(t.buy_id);
        mix(t.sell_id);
        mix(static_cast<uint64_t>(t.price));
        mix(t.qty);
        ++trades;
        qty += t.qty;
    }
};
}  // namespace nm
