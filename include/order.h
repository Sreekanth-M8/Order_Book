#pragma once

#include<cstdint>

namespace order_book{
    enum class Action: std::uint8_t{
        BUY,
        SELL
    };

    using OrderId = std::uint64_t;

    struct Trade{
        OrderId taker_id;
        OrderId maker_id;
        std::int64_t quantity;
        std::int64_t price;
        std::int64_t time;
    };

    struct alignas(64) Order{
        Order* next;
        Order* prev;

        OrderId id;
        Action action;
        std::int64_t price;
        std::int64_t quantity;
        std::int64_t remaining;
        std::int64_t time;
        std::int64_t flags;
    };
}

