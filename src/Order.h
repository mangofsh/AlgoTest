#pragma once

#include "Types.h"

namespace LOB {

    struct Order {
        OrderId id;
        Price price;
        Quantity quantity;
        Side side;

        // Intrusive doubly linked list pointers for O(1) removal from PriceLevel
        Order* prev = nullptr;
        Order* next = nullptr;

        Order() = default;

        Order(OrderId id, Price price, Quantity quantity, Side side)
            : id(id), price(price), quantity(quantity), side(side) {}
            
        // Reset for pool reuse
        void reset() {
            id = INVALID_ORDER_ID;
            price = INVALID_PRICE;
            quantity = 0;
            prev = nullptr;
            next = nullptr;
        }
    };

} // namespace LOB
