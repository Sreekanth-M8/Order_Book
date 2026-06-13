#pragma once

#include<cstdint>
#include "order.h"

namespace order_book{
    class PriceList{
        std::int64_t total_quantity = 0;
        Order* head = nullptr;
        Order* tail = nullptr;
    public:
        bool empty(){
            return head == nullptr;
        }
        void add_order(Order* order);
        Order* front();
        const Order* front() const;
        void pop_front();
        std::int64_t get_total_quantity() const{
            return total_quantity;
        }
        void reduce_total_quantity(std::int64_t amount){
            total_quantity -= amount;
        }
        void remove_order(Order* order);
    };
}