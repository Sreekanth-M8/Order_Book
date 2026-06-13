#pragma once

#include "order.h"
#include "order_pool.h"
#include "price_list.h"
#include "order_lookup.h"
#include "order_action_book.h"
#include <cstdint>

namespace order_book{
    struct NewOrder{
        OrderId id;
        Action action;
        std::int64_t price;
        std::int64_t quantity;
        std::int64_t time;
        std::int64_t flags;
    };
    class MatchEngine{
    private:
        OrderPool pool;
        OrderActionBook bids;
        OrderActionBook asks;
        OrderLookup lookup;
    public:
        explicit MatchEngine(std::size_t max_order);
        std::vector<Trade> add_order(const NewOrder& new_order);
        bool cancel_order(OrderId id);
        std::vector<Trade> modify_order(OrderId id, const NewOrder& new_order);
        const OrderActionBook& get_bids() const{
            return bids;
        }
        const OrderActionBook& get_asks() const{
            return asks;
        }
    };
}