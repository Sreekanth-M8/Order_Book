#include "match_engine.h"

namespace order_book{
    MatchEngine::MatchEngine(std::size_t max_orders): pool(max_orders), bids(Action::BUY), asks(Action::SELL), lookup() {}
    std::vector<Trade> MatchEngine::add_order(const NewOrder& new_order){
        std::vector<Trade> trades;

        Order* order = pool.allocate(); 
        if(!order){
            return trades;
        }
        order->id = new_order.id;
        order->action = new_order.action;
        order->price = new_order.price;
        order->quantity = new_order.quantity;
        order->remaining = new_order.quantity;
        order->time = new_order.time;
        order->flags = new_order.flags;
        order->next = nullptr;
        order->prev = nullptr;

        OrderActionBook own_side = (order->action == Action::BUY) ? bids : asks;
        OrderActionBook opp_side = (order->action == Action::SELL) ? bids : asks;
        while(order->remaining > 0 && !opp_side.empty()){
            std::int64_t best_price = opp_side.get_best_price();

            bool cross = (order->action == Action::BUY && order->price >= best_price) || (order->action == Action::SELL && order->price <= best_price);
            if(!cross){
                break;
            }
            PriceList* level = opp_side.get_best_price_level();
            Order* oldest = level->front();
            std::int64_t oldest_rem = oldest->remaining;
            std::int64_t qty = (order->remaining < oldest_rem) ? order->remaining : oldest_rem;

            Trade t;
            t.taker_id = order->id;
            t.maker_id = oldest->id;
            t.price = oldest->price;
            t.quantity = qty;
            t.time = order->time;

            order->remaining -= qty;

            if(qty == oldest_rem){
                level->pop_front();
                opp_side.erase_level_if_empty(oldest->price);
                lookup.erase(oldest->id);
                pool.deallocate(oldest);
            }
            else{
                oldest->remaining = oldest_rem - qty;
                level->reduce_total_quantity(qty);
            }
        }
        if(order->remaining > 0){
            own_side.insert_order(order);
            OrderA handle{order->action, order};
            lookup.insert(order->id, handle);
        }
        else{
            pool.deallocate(order);
        }
    }
    std::vector<Trade> MatchEngine::modify_order(OrderId id, const NewOrder& new_order){
        OrderA* handle = lookup.find(id);
        if(!handle){
            return {};
        }
        Order* o = handle->order;
        Action action = handle->action;
        OrderActionBook action_book = (action == Action::BUY) ? bids : asks;

        PriceList* level = action_book.find_price_level(o->price);
        if(level){
            level->remove_order(o);
            action_book.erase_level_if_empty(o->price);
        }
        lookup.erase(id);
        pool.deallocate(o);
        NewOrder replace = new_order;
        replace.id = id;
        return add_order(replace);
    }
    bool MatchEngine::cancel_order(OrderId id){
        OrderA* handle = lookup.find(id);
        if(!handle){
            return false;
        }
        Order* o = handle->order;
        Action action = handle->action;
        OrderActionBook action_book = (action == Action::BUY) ? bids : asks;

        PriceList* level = action_book.find_price_level(o->price);
        if(level){
            lookup.erase(id);
            return false;
        }
        level->remove_order(o);
        action_book.erase_level_if_empty(o->price);
        lookup.erase(id);
        pool.deallocate(o);
        return true;
    }

}
