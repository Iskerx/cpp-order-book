#include "order_book.hpp"

#include <algorithm>

namespace order_book {
namespace {

bool valid(const Order& order) {
    if (order.id <= 0 || order.quantity <= 0 ||
        (order.side != Side::Buy && order.side != Side::Sell)) {
        return false;
    }
    if (order.type == OrderType::Market) {
        return !order.limitPrice;
    }
    return order.type == OrderType::Limit && order.limitPrice.value_or(0) > 0;
}

bool crosses(const Order& order, Price price) {
    if (!order.limitPrice) {
        return true;
    }
    return order.side == Side::Buy ? price <= *order.limitPrice
                                   : price >= *order.limitPrice;
}

template <typename Levels>
void match(Order& incoming, Levels& opposite, std::vector<Trade>& trades) {
    // The map selects the best price. The queue preserves arrival order.
    while (incoming.quantity > 0 && !opposite.empty()) {
        auto level = opposite.begin();
        if (!crosses(incoming, level->first)) {
            break;
        }

        auto& queue = level->second;
        Order& maker = queue.front();
        const Quantity filled = std::min(incoming.quantity, maker.quantity);
        trades.push_back({maker.id, incoming.id, level->first, filled});
        incoming.quantity -= filled;
        maker.quantity -= filled;

        if (maker.quantity == 0) {
            queue.pop_front();
        }
        if (queue.empty()) {
            opposite.erase(level);
        }
    }
}

template <typename Levels>
bool removeOrder(Levels& levels, OrderId id) {
    for (auto level = levels.begin(); level != levels.end(); ++level) {
        auto& queue = level->second;
        auto found = std::find_if(queue.begin(), queue.end(),
                                  [id](const Order& order) { return order.id == id; });
        if (found != queue.end()) {
            queue.erase(found);
            if (queue.empty()) {
                levels.erase(level);
            }
            return true;
        }
    }
    return false;
}

template <typename Levels>
std::vector<Order> collect(const Levels& levels) {
    std::vector<Order> orders;
    for (const auto& level : levels) {
        const auto& queue = level.second;
        orders.insert(orders.end(), queue.begin(), queue.end());
    }
    return orders;
}

} // namespace

Submission OrderBook::submit(const Order& order) {
    if (!valid(order)) {
        return {SubmitStatus::InvalidOrder, {}, 0, 0};
    }
    if (!acceptedIds_.insert(order.id).second) {
        return {SubmitStatus::DuplicateId, {}, 0, 0};
    }

    Submission result{SubmitStatus::Accepted, {}, 0, 0};
    Order incoming = order;
    if (incoming.side == Side::Buy) {
        match(incoming, asks_, result.trades);
    } else {
        match(incoming, bids_, result.trades);
    }

    if (incoming.quantity == 0) {
        return result;
    }
    if (!incoming.limitPrice) {
        result.cancelledQuantity = incoming.quantity;
        return result;
    }

    if (incoming.side == Side::Buy) {
        bids_[*incoming.limitPrice].push_back(incoming);
    } else {
        asks_[*incoming.limitPrice].push_back(incoming);
    }
    result.restingQuantity = incoming.quantity;
    return result;
}

bool OrderBook::cancel(OrderId id) {
    return removeOrder(bids_, id) || removeOrder(asks_, id);
}

BookSnapshot OrderBook::snapshot() const {
    return {collect(bids_), collect(asks_)};
}

} // namespace order_book
