#include "engine.h"
#include <iostream>
#include <algorithm> // For std::min

// Constructor implementation
Engine::Engine() {
    current_order_id = 0;
}

void Engine::add_order(double price, int quantity, bool is_bid) {
    int new_order_id = current_order_id++;
    Order new_order(new_order_id, is_bid, quantity, price);

    // Store the authoritative copy in the map
    orders_map[new_order_id] = new_order;

    if (is_bid) {
        bids.push(new_order);
    } else {
        asks.push(new_order);
    }
    
    // After any addition, try to match
    match_orders();
}

void Engine::cancel_order(int order_id) {
    // Find the order in our map and set its quantity to 0.
    // This is the "lazy deletion" part.
    if (orders_map.count(order_id)) {
        orders_map.at(order_id).quantity = 0;
        std::cout << "Cancelled Order ID: " << order_id << std::endl;
    } else {
        std::cout << "Error: Cannot cancel. Order ID " << order_id << " not found." << std::endl;
    }
}

void Engine::match_orders() {
    while (!bids.empty() && !asks.empty() && bids.top().price >= asks.top().price) {
        Order top_bid = bids.top();
        Order top_ask = asks.top();

        // Check our map to see if the top orders are still valid (not cancelled)
        if (orders_map.at(top_bid.order_id).quantity == 0) {
            bids.pop();
            continue;
        }
        if (orders_map.at(top_ask.order_id).quantity == 0) {
            asks.pop();
            continue;
        }

        // Determine trade quantity and price
        int trade_quantity = std::min(orders_map.at(top_bid.order_id).quantity, orders_map.at(top_ask.order_id).quantity);
        double trade_price = top_ask.price; // Trade happens at the price of the resting order (the ask)

        Trade new_trade(trade_price, trade_quantity);
        std::cout << "TRADE EXECUTED: " << new_trade.quantity << " shares @ " << new_trade.price << std::endl;

        // Update quantities in the authoritative map
        orders_map.at(top_bid.order_id).quantity -= trade_quantity;
        orders_map.at(top_ask.order_id).quantity -= trade_quantity;

        // Remove from heaps if fully filled
        if (orders_map.at(top_bid.order_id).quantity == 0) {
            bids.pop();
        }
        if (orders_map.at(top_ask.order_id).quantity == 0) {
            asks.pop();
        }
    }
}