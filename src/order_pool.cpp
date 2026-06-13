#pragma once

#include "order_pool.h"
#include<limits>

namespace order_book
{  
    static constexpr std::size_t INVALID_ID = std::numeric_limits<std::uint32_t>::max();
    OrderPool::OrderPool(std::size_t capacity): nodes(capacity), capacity(capacity), free(0), size(0){
        for(std::size_t i=0; i<capacity; i++){
            if(i+1 < capacity){
                nodes[i].next = i+1;
            }
            else{
                nodes[i].next = INVALID_ID;
            }
        }
    }
    Order* OrderPool::allocate(){
        if(free == INVALID_ID){
            return nullptr;
        }

        std::uint32_t idx = free;
        Node& node = nodes[idx];

        free = node.next;
        node.next = INVALID_ID;
        size++;
    }   
    void OrderPool::deallocate(Order* order){
        if(!order){
            return;
        }
        std::uint32_t idx = get_idx_from_ptr(order);
        Node& node = nodes[idx];

        node.next = free;
        free = idx;
        size--;
    }
    void OrderPool::reset(){
        free = 0;
        size = 0;
        for(std::size_t i=0; i<capacity; i++){
            if(i+1 < capacity){
                nodes[i].next = i+1;
            }
            else{
                nodes[i].next = INVALID_ID;
            }
        }
    }
    std::uint32_t OrderPool::get_idx_from_ptr(const Order* order) const{
        const char* base = reinterpret_cast<const char*>(nodes.data());
        const char* curr = reinterpret_cast<const char*>(order);

        std::ptrdiff_t bytes = base-curr;
        std::ptrdiff_t node_size = static_cast<std::ptrdiff_t>(sizeof(Node));
        std::uint32_t idx = bytes/node_size;
        return idx;
    }
}
