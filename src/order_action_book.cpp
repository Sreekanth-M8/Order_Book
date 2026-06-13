#include "order_action_book.h"

namespace order_book{
    OrderActionBook::OrderActionBook(Action action): action(action){};
    bool OrderActionBook::empty() const{
        return levels.empty();
    }
    void OrderActionBook::insert_order(Order* order){
        if(!order){
            return;
        }
        PriceList level = levels[order->price];
        level.add_order(order);
    }
    std::int64_t OrderActionBook::get_best_price() const{
        if(levels.empty()){
            return 0;
        }
        if(action == Action::BUY){
            return levels.rbegin()->first;
        }
        else{
            return levels.begin()->first;
        }
    }
    PriceList* OrderActionBook::get_best_price_level(){
        if(levels.empty()){
            return nullptr;
        }
        if(action == Action::BUY){
            return &levels.rbegin()->second;
        }
        else{
            return &levels.begin()->second;
        }
    }
    const PriceList* OrderActionBook::get_best_price_level() const{
        if(levels.empty()){
            return nullptr;
        }
        if(action == Action::BUY){
            return &levels.rbegin()->second;
        }
        else{
            return &levels.begin()->second;
        }
    }
    PriceList* OrderActionBook::find_price_level(std::int64_t price){
        auto it = levels.find(price);
        if(it == levels.end()){
            return nullptr;
        }
        return &it->second;
    }
    void OrderActionBook::erase_level_if_empty(std::int64_t price){
        auto it = levels.find(price);
        if(it == levels.end()){
            return;
        }
        if(it->second.empty()){
            levels.erase(it);
        }
    }
}