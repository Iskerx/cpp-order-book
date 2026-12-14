#ifndef CPP_ORDER_BOOK_PARSE_POSITIVE_INT_HPP
#define CPP_ORDER_BOOK_PARSE_POSITIVE_INT_HPP

#include <charconv>
#include <cstdint>
#include <optional>
#include <string_view>
#include <system_error>

namespace order_book::csv {

// Parses a nonempty field containing a positive decimal integer.
[[nodiscard]] inline std::optional<std::int64_t> parsePositiveInt(
    std::string_view field) {
    if (field.empty()) {
        return std::nullopt;
    }

    std::int64_t value = 0;
    const auto* end = field.data() + field.size();
    const auto result = std::from_chars(field.data(), end, value);

    if (result.ec != std::errc{} || result.ptr != end || value <= 0) {
        return std::nullopt;
    }

    return value;
}

} // namespace order_book::csv

#endif
