#pragma once

#include <cstdint>
#include <limits>

namespace LOB {

    using Price = double;
    using Quantity = uint64_t;
    using OrderId = uint64_t;

    enum class Side : uint8_t {
        Buy,
        Sell
    };

    enum class OrderType : uint8_t {
        Limit,
        Market
    };

    constexpr Price INVALID_PRICE = std::numeric_limits<Price>::quiet_NaN();
    constexpr OrderId INVALID_ORDER_ID = 0;

} // namespace LOB
