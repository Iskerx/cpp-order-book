#include "csv.hpp"
#include "parse_positive_int.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>

namespace order_book::csv {
namespace {

std::int64_t number(const std::string& field, const char* name) {
    auto value = parsePositiveInt(field);
    if (!value) {
        throw std::invalid_argument(std::string("Invalid positive integer in ") + name);
    }
    return *value;
}

} // namespace

Command parse(const std::string& line) {
    if (std::count(line.begin(), line.end(), ',') != 4) {
        throw std::invalid_argument("Expected five CSV fields");
    }

    std::istringstream input(line);
    std::string type, id, side, price, quantity;
    std::getline(input, type, ',');
    std::getline(input, id, ',');
    std::getline(input, side, ',');
    std::getline(input, price, ',');
    std::getline(input, quantity);
    const auto orderId = number(id, "id");

    if (type == "CANCEL") {
        if (!side.empty() || !price.empty() || !quantity.empty()) {
            throw std::invalid_argument("CANCEL requires only an id");
        }
        return Cancel{orderId};
    }
    if (side != "BUY" && side != "SELL") {
        throw std::invalid_argument("Expected BUY or SELL");
    }
    Order order{orderId, side == "BUY" ? Side::Buy : Side::Sell,
                OrderType::Market, std::nullopt, number(quantity, "quantity")};
    if (type == "LIMIT") {
        order.type = OrderType::Limit;
        order.limitPrice = number(price, "price_gr");
    } else if (type != "MARKET" || !price.empty()) {
        throw std::invalid_argument("Expected LIMIT with price or MARKET without price");
    }
    return order;
}

} // namespace order_book::csv
