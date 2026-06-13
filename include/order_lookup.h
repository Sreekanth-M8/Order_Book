#pragma once

#include <unordered_map>
#include <cstdint>
#include "order.h"

namespace order_book{
    struct OrderA{
        Action action;
        Order* order;
    };
    
    class OrderLookup{
    private:
        std::unordered_map<OrderId, OrderA> table;
    public:
        OrderLookup() = default;
        void insert(OrderId id, const OrderA& handle);
        const OrderA* find(OrderId id) const;
        OrderA* find(OrderId);
        void erase(OrderId id);
        void clear();
    };
}