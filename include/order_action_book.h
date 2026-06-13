#pragma once

#include <boost/container/flat_map.hpp>
#include <map>
#include <cstdint>
#include "order.h"
#include "price_list.h"

namespace order_book{
    class OrderActionBook{
    private:
        Action action;
        using flat_map = boost::container::flat_map<std::int64_t, PriceList>;
        flat_map levels;
    public:
        explicit OrderActionBook(Action action);
        bool empty() const;
        void insert_order(Order* order);
        std::int64_t get_best_price() const;
        PriceList* get_best_price_level();
        const PriceList* get_best_price_level() const;

        PriceList* find_price_level(std::int64_t price);
        void erase_level_if_empty(std::int64_t price);
        
    };
}