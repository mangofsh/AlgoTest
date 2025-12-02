#include "OrderBook.h"
#include <iostream>

namespace LOB {

    bool OrderBook::addOrder(OrderId id, Side side, Price price, Quantity quantity) {
        if (order_lookup_.find(id) != order_lookup_.end()) {
            return false; // Duplicate ID
        }

        if (quantity == 0) {
            return false;
        }

        // Create the order object from the pool
        Order* order = order_pool_.acquire(id, price, quantity, side);
        order_lookup_[id] = order;

        // Try to match immediately
        match(order);

        // If order still has quantity, add to book
        if (order->quantity > 0) {
            if (side == Side::Buy) {
                auto& level = bids_[price];
                level.price = price;
                level.addOrder(order);
            } else {
                auto& level = asks_[price];
                level.price = price;
                level.addOrder(order);
            }
        } else {
            // Fully executed, release back to pool
            order_lookup_.erase(id);
            order_pool_.release(order);
        }

        return true;
    }

    bool OrderBook::cancelOrder(OrderId id) {
        auto it = order_lookup_.find(id);
        if (it == order_lookup_.end()) {
            return false;
        }

        Order* order = it->second;
        
        // Remove from price level
        if (order->side == Side::Buy) {
            auto level_it = bids_.find(order->price);
            if (level_it != bids_.end()) {
                level_it->second.removeOrder(order);
                if (level_it->second.isEmpty()) {
                    bids_.erase(level_it);
                }
            }
        } else {
            auto level_it = asks_.find(order->price);
            if (level_it != asks_.end()) {
                level_it->second.removeOrder(order);
                if (level_it->second.isEmpty()) {
                    asks_.erase(level_it);
                }
            }
        }

        // Remove from lookup and release to pool
        order_lookup_.erase(it);
        order_pool_.release(order);
        return true;
    }

    void OrderBook::match(Order* incoming_order) {
        if (incoming_order->side == Side::Buy) {
            // Buying: match against lowest asks
            auto it = asks_.begin();
            while (it != asks_.end() && incoming_order->quantity > 0) {
                Price ask_price = it->first;
                if (ask_price > incoming_order->price) {
                    break; // No more matching prices
                }

                PriceLevel& level = it->second;
                Order* book_order = level.head;
                
                while (book_order && incoming_order->quantity > 0) {
                    Quantity trade_qty = std::min(incoming_order->quantity, book_order->quantity);
                    
                    // Execute trade (in a real system, we would generate a trade event here)
                    // std::cout << "Trade: " << trade_qty << " @ " << ask_price << std::endl;

                    incoming_order->quantity -= trade_qty;
                    book_order->quantity -= trade_qty;
                    level.total_quantity -= trade_qty;

                    Order* next_book_order = book_order->next;

                    if (book_order->quantity == 0) {
                        // Remove filled book order
                        level.removeOrder(book_order);
                        order_lookup_.erase(book_order->id);
                        order_pool_.release(book_order);
                    }
                    
                    book_order = next_book_order;
                }

                if (level.isEmpty()) {
                    it = asks_.erase(it);
                } else {
                    ++it;
                }
            }
        } else {
            // Selling: match against highest bids
            auto it = bids_.begin();
            while (it != bids_.end() && incoming_order->quantity > 0) {
                Price bid_price = it->first;
                if (bid_price < incoming_order->price) {
                    break; // No more matching prices
                }

                PriceLevel& level = it->second;
                Order* book_order = level.head;

                while (book_order && incoming_order->quantity > 0) {
                    Quantity trade_qty = std::min(incoming_order->quantity, book_order->quantity);
                    
                    // Execute trade
                    // std::cout << "Trade: " << trade_qty << " @ " << bid_price << std::endl;

                    incoming_order->quantity -= trade_qty;
                    book_order->quantity -= trade_qty;
                    level.total_quantity -= trade_qty;

                    Order* next_book_order = book_order->next;

                    if (book_order->quantity == 0) {
                        level.removeOrder(book_order);
                        order_lookup_.erase(book_order->id);
                        order_pool_.release(book_order);
                    }

                    book_order = next_book_order;
                }

                if (level.isEmpty()) {
                    it = bids_.erase(it);
                } else {
                    ++it;
                }
            }
        }
    }

    Quantity OrderBook::getVolumeAtPrice(Price price) const {
        if (bids_.count(price)) return bids_.at(price).total_quantity;
        if (asks_.count(price)) return asks_.at(price).total_quantity;
        return 0;
    }

    Order* OrderBook::getOrder(OrderId id) const {
        auto it = order_lookup_.find(id);
        if (it != order_lookup_.end()) {
            return it->second;
        }
        return nullptr;
    }

} // namespace LOB
