#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include "OrderBook.h"

using namespace LOB;

struct OrderData {
    OrderId id;
    Side side;
    Price price;
    Quantity quantity;
};

void generateOrders(size_t count, std::vector<OrderData>& orders) {
    orders.reserve(count);
    
    std::mt19937 rng(42); // Fixed seed for reproducibility
    std::uniform_int_distribution<int> side_dist(0, 1);
    std::uniform_real_distribution<double> price_dist(90.0, 110.0);
    std::uniform_int_distribution<uint64_t> qty_dist(1, 100);

    for (size_t i = 1; i <= count; ++i) {
        OrderData data;
        data.id = i;
        data.side = (side_dist(rng) == 0) ? Side::Buy : Side::Sell;
        // Round price to 2 decimal places to increase matching probability
        double raw_price = price_dist(rng);
        data.price = std::round(raw_price * 100.0) / 100.0;
        data.quantity = qty_dist(rng);
        orders.push_back(data);
    }
}

int main() {
    const size_t NUM_ORDERS = 1000000;
    std::vector<OrderData> orders;
    
    std::cout << "Generating " << NUM_ORDERS << " orders..." << std::endl;
    generateOrders(NUM_ORDERS, orders);
    
    OrderBook book;
    
    std::cout << "Processing orders..." << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    for (const auto& order : orders) {
        book.addOrder(order.id, order.side, order.price, order.quantity);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double total_seconds = duration.count() / 1000000.0;
    double ops = NUM_ORDERS / total_seconds;
    double avg_latency = duration.count() / (double)NUM_ORDERS;
    
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "Total Time:       " << total_seconds << " s" << std::endl;
    std::cout << "Orders Per Sec:   " << ops << " OPS" << std::endl;
    std::cout << "Avg Latency:      " << avg_latency << " micros/order" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;
    
    return 0;
}
