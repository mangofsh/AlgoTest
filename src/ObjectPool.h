#pragma once

#include <vector>
#include <memory>
#include <cassert>
#include <iostream>

namespace LOB {

    template <typename T, size_t BlockSize = 1024>
    class ObjectPool {
    public:
        ObjectPool() {
            expand();
        }

        ~ObjectPool() = default;

        // Disable copy and move to prevent accidental issues with pointer stability if not handled carefully
        // (Though with this design, the pool itself moving wouldn't invalidate pointers to objects, 
        // but let's be safe).
        ObjectPool(const ObjectPool&) = delete;
        ObjectPool& operator=(const ObjectPool&) = delete;

        template <typename... Args>
        T* acquire(Args&&... args) {
            if (free_list_.empty()) {
                expand();
            }
            T* ptr = free_list_.back();
            free_list_.pop_back();
            new (ptr) T(std::forward<Args>(args)...); // Placement new
            return ptr;
        }

        void release(T* ptr) {
            if (!ptr) return;
            ptr->~T(); // Explicit destructor call
            free_list_.push_back(ptr);
        }

    private:
        void expand() {
            // Allocate a new block
            auto new_block = std::make_unique<T[]>(BlockSize);
            
            // Add all slots in the new block to the free list
            // We iterate in reverse so that popping from back gives us the first element (cache locality)
            for (size_t i = 0; i < BlockSize; ++i) {
                free_list_.push_back(&new_block[BlockSize - 1 - i]);
            }
            
            blocks_.push_back(std::move(new_block));
        }

        std::vector<std::unique_ptr<T[]>> blocks_;
        std::vector<T*> free_list_;
    };

} // namespace LOB
