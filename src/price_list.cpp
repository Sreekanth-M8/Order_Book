#pragma once

#include "price_list.h"

namespace order_book{
    void PriceList::add_order(Order* order){
        if(!order){
            return;
        }
        order->next = nullptr;
        order->prev = tail;
        if(tail){
            tail->next = order;
        }
        else{
            head = order;
        }
        tail = order;
        total_quantity += order->remaining;
    }
    Order* PriceList::front(){
        return head;
    }
    const Order* PriceList::front() const{
        return head;
    }
    void PriceList::pop_front(){
        if(!head){
            return;
        }
        Order* tmp = head;
        total_quantity -= head->remaining;

        head = head->next;

        if(head){
            head->prev = nullptr;
        }
        else{
            tail = nullptr;
        }

        tmp->next = nullptr;
        tmp->prev = nullptr;
    }
    void PriceList::remove_order(Order* order){
        if(!order){
            return;
        }
        total_quantity -= order->remaining;

        Order* prev = order->prev;
        Order* next = order->next;

        if(prev){
            prev->next = next;
        }
        else{
            head = next;
        }
        if(next){
            next->prev = prev;
        }
        else{
            tail = prev;
        }

        order->prev = nullptr;
        order->next = nullptr;
    }

}