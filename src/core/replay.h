#pragma once

#include "core/book_concept.h"
#include "core/types.h"

namespace nm {
template <OrderBookLike Book, class Sink>
inline void apply(Book& book, const OrderEvent& e, Sink& sink) {
    switch (e.type) {
        case EventType::Add:    book.submit({e.id, e.price, e.qty, e.side, OrderType::Limit},  sink); break;
        case EventType::Market: book.submit({e.id, e.price, e.qty, e.side, OrderType::Market}, sink); break;
        case EventType::Cancel: book.cancel(e.id); break;
        case EventType::End:    break;
    }
}
}  // namespace nm
