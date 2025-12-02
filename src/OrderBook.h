#pragma once

#include <map>
#include <unordered_map>
#include <vector>
#include <functional>

#include "Types.h"
#include "Order.h"
#include "ObjectPool.h"

namespace LOB {

    // Represents a price level in the order book (a queue of orders at the same price)
    struct PriceLevel {
        Price price;
        Quantity total_quantity = 0;
        Order* head = nullptr;
        Order* tail = nullptr;

        void addOrder(Order* order) {
            order->prev = tail;
            order->next = nullptr;
            if (tail) {
                tail->next = order;
            } else {
                head = order;
            }
            tail = order;
            total_quantity += order->quantity;
        }

        void removeOrder(Order* order) {
            if (order->prev) {
                order->prev->next = order->next;
            } else {
                head = order->next;
            }
            if (order->next) {
                order->next->prev = order->prev;
            } else {
                tail = order->prev;
            }
            total_quantity -= order->quantity;
        }
        
        bool isEmpty() const {
            return head == nullptr;
        }
    };

    class OrderBook {
    public:
        OrderBook() = default;
        ~OrderBook() = default;

        // Returns true if order was fully executed or added to book. 
        // Returns false if rejected (e.g. duplicate ID).
        bool addOrder(OrderId id, Side side, Price price, Quantity quantity);
        
        // Returns true if cancelled, false if not found
        bool cancelOrder(OrderId id);

        // For inspection/debugging
        Quantity getVolumeAtPrice(Price price) const;
        Order* getOrder(OrderId id) const;

    private:
        void match(Order* order);

        // Bids: High to Low
        std::map<Price, PriceLevel, std::greater<Price>> bids_;
        // Asks: Low to High
        std::map<Price, PriceLevel, std::less<Price>> asks_;

        std::unordered_map<OrderId, Order*> order_lookup_;
        ObjectPool<Order> order_pool_;
    };

} // namespace LOB
