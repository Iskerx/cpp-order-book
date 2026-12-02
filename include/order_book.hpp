#ifndef CPP_ORDER_BOOK_ORDER_BOOK_HPP
#define CPP_ORDER_BOOK_ORDER_BOOK_HPP

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <unordered_set>
#include <vector>

namespace order_book {

using OrderId = std::int64_t;
using Price = std::int64_t; // Prices are expressed in grosz.
using Quantity = std::int64_t;

enum class Side { Buy, Sell };
enum class OrderType { Limit, Market };
enum class SubmitStatus { Accepted, InvalidOrder, DuplicateId };

struct Order {
    OrderId id;
    Side side;
    OrderType type;
    std::optional<Price> limitPrice;
    Quantity quantity;
};

struct Trade {
    OrderId makerId;
    OrderId takerId;
    Price price;
    Quantity quantity;
};

struct Submission {
    SubmitStatus status;
    std::vector<Trade> trades;
    Quantity restingQuantity;
    Quantity cancelledQuantity;
};

struct BookSnapshot {
    std::vector<Order> bids;
    std::vector<Order> asks;
};

class OrderBook {
public:
    // IDs and quantities must be positive. Limit orders require a positive
    // price and market orders require no price. Accepted IDs cannot be reused.
    // Trades use the resting order's price. An unmatched market remainder
    // is cancelled. An unmatched limit remainder rests in the book.
    [[nodiscard]] Submission submit(const Order& order);

    // Returns true if an active order was removed.
    [[nodiscard]] bool cancel(OrderId id);

    // Each side is ordered by best price, then arrival order at that price.
    // Each order's quantity is its remaining quantity.
    [[nodiscard]] BookSnapshot snapshot() const;

private:
    std::map<Price, std::deque<Order>, std::greater<Price>> bids_;
    std::map<Price, std::deque<Order>> asks_;
    std::unordered_set<OrderId> acceptedIds_;
};

} // namespace order_book

#endif
