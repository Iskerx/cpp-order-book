#include "order_book.hpp"

#include <iostream>
#include <stdexcept>

using namespace order_book;

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void priceAndTime() {
    OrderBook book;
    check(book.submit({1, Side::Sell, OrderType::Limit, 102, 3}).restingQuantity == 3, "ask");
    check(book.submit({2, Side::Sell, OrderType::Limit, 100, 4}).restingQuantity == 4, "best ask");
    check(book.submit({3, Side::Sell, OrderType::Limit, 100, 6}).restingQuantity == 6, "second ask");
    auto buy = book.submit({4, Side::Buy, OrderType::Limit, 101, 7});
    check(buy.trades.size() == 2, "two fills");
    const auto& first = buy.trades[0];
    check(first.makerId == 2 && first.takerId == 4 && first.price == 100 &&
          first.quantity == 4, "maker price and FIFO");
    check(buy.trades[1].makerId == 3 && buy.trades[1].quantity == 3, "partial fill");
    auto asks = book.snapshot().asks;
    check(asks.size() == 2 && asks[0].quantity == 3 && asks[1].id == 1, "ask snapshot");
    auto sweep = book.submit({5, Side::Buy, OrderType::Market, std::nullopt, 9});
    check(sweep.trades.size() == 2 && sweep.trades[1].price == 102 &&
          sweep.cancelledQuantity == 3 && book.snapshot().asks.empty(), "market sweep");
}

void limitAndCancel() {
    OrderBook book;
    check(book.submit({1, Side::Buy, OrderType::Limit, 90, 2}).restingQuantity == 2, "bid");
    check(book.submit({2, Side::Buy, OrderType::Limit, 95, 4}).restingQuantity == 4, "best bid");
    auto sell = book.submit({3, Side::Sell, OrderType::Limit, 92, 7});
    check(sell.trades.size() == 1 && sell.trades[0].makerId == 2 &&
          sell.trades[0].price == 95 && sell.restingQuantity == 3, "limit boundary");
    check(book.cancel(3) && !book.cancel(3) && !book.cancel(2), "cancel only active");
    check(book.cancel(1) && book.snapshot().bids.empty(), "cancel bid");
    check(book.submit({3, Side::Buy, OrderType::Limit, 95, 1}).status ==
          SubmitStatus::DuplicateId, "reuse after cancellation");
}

void validation() {
    OrderBook book;
    for (const auto& order : std::vector<Order>{
             {0, Side::Buy, OrderType::Limit, 1, 1},
             {1, Side::Buy, OrderType::Limit, 0, 1},
             {1, Side::Buy, OrderType::Limit, std::nullopt, 1},
             {1, Side::Sell, OrderType::Market, 1, 1},
             {1, Side::Sell, OrderType::Market, std::nullopt, -1}}) {
        check(book.submit(order).status == SubmitStatus::InvalidOrder, "invalid order");
    }
    Order market{1, Side::Sell, OrderType::Market, std::nullopt, 5};
    check(book.submit(market).cancelledQuantity == 5, "empty market");
    check(book.submit(market).status == SubmitStatus::DuplicateId, "reuse after expiry");
}

int main() {
    try {
        priceAndTime();
        limitAndCancel();
        validation();
        std::cout << "OrderBook tests passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
