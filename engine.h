#ifndef ENGINE_H
#define ENGINE_H

#include <queue>
#include <vector>
#include <unordered_map>
#include <string>

// Using a struct makes members public by default.
// Added a constructor for easy object creation.
struct Order {
    int order_id;
    bool is_bid;
    int quantity;
    double price;

    // Constructor
    Order(int id, bool bid, int qty, double prc)
        : order_id(id), is_bid(bid), quantity(qty), price(prc) {}

    // Default constructor for map access
    Order() : order_id(-1), is_bid(false), quantity(0), price(0.0) {}
};

// Simple struct for trades, with a constructor.
struct Trade {
    double price;
    int quantity;
    
    Trade(double p, int q) : price(p), quantity(q) {}
};

// A custom comparator for the bids heap (Max-Heap by price)
struct BidComparator {
    bool operator()(const Order& a, const Order& b) const {
        return a.price < b.price; // Higher price has higher priority
    }
};

// A custom comparator for the asks heap (Min-Heap by price)
struct AskComparator {
    bool operator()(const Order& a, const Order& b) const {
        return a.price > b.price; // Lower price has higher priority
    }
};


class Engine {
private:
    // Properly declare the priority queues with their custom comparators
    std::priority_queue<Order, std::vector<Order>, BidComparator> bids;
    std::priority_queue<Order, std::vector<Order>, AskComparator> asks;
    
    // This map stores the authoritative state of all active orders
    std::unordered_map<int, Order> orders_map;
    
    int current_order_id;

    // This is an internal function to run the matching logic
    void match_orders();

public:
    // Constructor to initialize the engine's state
    Engine();

    // Public functions to interact with the engine
    void add_order(double price, int quantity, bool is_bid);
    void cancel_order(int order_id);
};

#endif // ENGINE_H