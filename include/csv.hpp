#pragma once

#include "order_book.hpp"
#include <string>
#include <variant>

namespace order_book::csv {

struct Cancel {
    OrderId id;
};

using Command = std::variant<Order, Cancel>;
inline constexpr char header[] = "type,id,side,price_gr,quantity";

Command parse(const std::string& line);

} // namespace order_book::csv
