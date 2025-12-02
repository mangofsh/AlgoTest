# Low-Latency Order Book

A high-performance Limit Order Book (LOB) implementation in C++, designed for low-latency trading applications.

## Overview

This project implements a matching engine that handles limit orders with a focus on minimizing latency and memory overhead. It employs efficient data structures and memory management techniques to achieve high throughput.

## Key Features

*   **Efficient Data Structures**:
    *   Uses `std::map` for maintaining ordered price levels (Bids: High-to-Low, Asks: Low-to-High).
    *   Uses `std::unordered_map` for O(1) order lookups by Order ID.
    *   Doubly-linked lists for O(1) insertion and removal of orders within a price level.
*   **Memory Management**:
    *   **Object Pool**: A custom `ObjectPool` allocator is used for `Order` objects to prevent frequent heap allocations/deallocations and reduce memory fragmentation.
*   **Core Functionality**:
    *   **Add Order**: Supports Limit Buy and Sell orders.
    *   **Cancel Order**: Efficient cancellation of existing orders.
    *   **Matching**: Automatic matching of incoming orders against the book.

## Project Structure

*   `src/OrderBook.h` / `.cpp`: Core logic for the Order Book and matching engine.
*   `src/Order.h`: Definition of the `Order` struct.
*   `src/ObjectPool.h`: Template implementation of a memory pool.
*   `src/Types.h`: Type definitions for Price, Quantity, OrderId, etc.
*   `src/benchmark.cpp`: A benchmarking tool to measure throughput and latency.
*   `src/main.cpp`: Main entry point / example usage.

## Building the Project

You can compile the project using a C++ compiler that supports C++11 or later.

### Example (g++):

```bash
# Compile the benchmark
g++ -O3 -std=c++17 src/benchmark.cpp src/OrderBook.cpp -o benchmark.exe

# Compile the main application (if applicable)
g++ -O3 -std=c++17 src/main.cpp src/OrderBook.cpp -o lob_test.exe
```

## Benchmarking

The project includes a `benchmark` application that generates random orders to stress-test the order book.

To run the benchmark:

```bash
./benchmark.exe
```

**Expected Output:**

The benchmark will generate a set number of orders (e.g., 1,000,000), process them, and report:
*   **Total Time**: Total execution time.
*   **Orders Per Sec (OPS)**: Throughput of the matching engine.
*   **Avg Latency**: Average time taken to process a single order (in microseconds).

## Implementation Details

*   **Price Levels**: Each price level contains a queue of orders. New orders are added to the tail, and matching happens from the head (Price-Time Priority).
*   **Matching Logic**:
    *   Incoming **Buy** orders are matched against the lowest available **Ask**.
    *   Incoming **Sell** orders are matched against the highest available **Bid**.
    *   If an order cannot be fully filled, the remainder is added to the book.
