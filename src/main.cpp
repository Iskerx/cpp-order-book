#include "csv.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace order_book;

std::size_t execute(OrderBook& book, const csv::Command& command) {
    if (auto cancel = std::get_if<csv::Cancel>(&command)) {
        bool removed = book.cancel(cancel->id);
        std::cout << (removed ? "CANCELLED " : "INACTIVE ") << cancel->id << '\n';
        return 0;
    }

    const auto& order = std::get<Order>(command);
    auto result = book.submit(order);
    if (result.status != SubmitStatus::Accepted) {
        throw std::invalid_argument(result.status == SubmitStatus::DuplicateId
                                        ? "Duplicate order id" : "Invalid order");
    }
    for (const auto& trade : result.trades) {
        std::cout << "TRADE maker=" << trade.makerId << " taker=" << trade.takerId
                  << " price_gr=" << trade.price << " qty=" << trade.quantity << '\n';
    }
    if (result.cancelledQuantity > 0) {
        std::cout << "EXPIRED id=" << order.id << " qty=" << result.cancelledQuantity << '\n';
    }
    return result.trades.size();
}

void printSide(const char* label, const std::vector<Order>& orders) {
    std::cout << label << " (id price_gr quantity)\n";
    for (const auto& order : orders) {
        std::cout << order.id << ' ' << *order.limitPrice << ' ' << order.quantity << '\n';
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2 || std::string(argv[1]) == "--help") {
        std::cout << "Usage: order_book <orders.csv>\n";
        return argc == 2 ? 0 : 1;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open " << argv[1] << '\n';
        return 1;
    }

    OrderBook book;
    std::size_t lineNumber = 0;
    std::size_t trades = 0;
    std::string line;
    try {
        while (std::getline(input, line)) {
            ++lineNumber;
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (lineNumber == 1) {
                if (line.rfind("\xEF\xBB\xBF", 0) == 0) {
                    line.erase(0, 3);
                }
                if (line != csv::header) {
                    throw std::invalid_argument(std::string("Expected header ") + csv::header);
                }
            } else if (!line.empty()) {
                trades += execute(book, csv::parse(line));
            }
        }
    } catch (const std::invalid_argument& error) {
        std::cerr << argv[1] << ':' << lineNumber << ": " << error.what() << '\n';
        return 1;
    }
    if (input.bad() || lineNumber == 0) {
        std::cerr << "Empty or unreadable file\n";
        return 1;
    }
    auto snapshot = book.snapshot();
    std::cout << "TRADES " << trades << '\n';
    printSide("BIDS", snapshot.bids);
    printSide("ASKS", snapshot.asks);
}
