#include <iostream>
#include <cassert>
#include "OrderBook.h"

using namespace LOB;

int main() {
    OrderBook book;

    std::cout << "Adding Sell Order: 100 @ 10.5" << std::endl;
    book.addOrder(1, Side::Sell, 10.5, 100);
    assert(book.getVolumeAtPrice(10.5) == 100);

    std::cout << "Adding Buy Order: 50 @ 10.5 (Match 50)" << std::endl;
    book.addOrder(2, Side::Buy, 10.5, 50);
    
    // Should have matched 50, leaving 50 on the sell side
    assert(book.getVolumeAtPrice(10.5) == 50);
    assert(book.getOrder(1) != nullptr);
    assert(book.getOrder(1)->quantity == 50);
    assert(book.getOrder(2) == nullptr); // Fully executed

    std::cout << "Adding Buy Order: 60 @ 10.5 (Match 50, Rest 10)" << std::endl;
    book.addOrder(3, Side::Buy, 10.5, 60);

    // Should have matched the remaining 50 of Order 1. Order 1 is gone.
    // Order 3 should have 10 remaining on the Buy side.
    assert(book.getVolumeAtPrice(10.5) == 10);
    assert(book.getOrder(1) == nullptr);
    assert(book.getOrder(3) != nullptr);
    assert(book.getOrder(3)->quantity == 10);
    assert(book.getOrder(3)->side == Side::Buy);

    std::cout << "Cancelling Order 3" << std::endl;
    book.cancelOrder(3);
    assert(book.getVolumeAtPrice(10.5) == 0);
    assert(book.getOrder(3) == nullptr);

    std::cout << "All tests passed!" << std::endl;

    return 0;
}
