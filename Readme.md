# High-Performance Order Book Matching Engine

This project is a C++ simulation of a high-frequency trading (HFT) **limit order book**. It's the core component of any modern financial exchange, responsible for matching buy and sell orders for an asset.

This engine is built with a focus on **performance and efficiency**, using advanced data structures to handle operations in logarithmic time, which is critical in real-world trading systems where millions of orders are processed every second.

---

## 🔑 Key Concepts Explained

To understand this project, let's define the basic terms used in financial markets:

* **Order Book**: Imagine a digital marketplace for a single stock. The order book is a list of all current buy and sell orders from all participants.
* **Bid**: A **bid** is an order to **buy** an asset at a specific price or lower. The highest bid price is called the "best bid" because it shows the most someone is willing to pay right now.
* **Ask (or Offer)**: An **ask** is an order to **sell** an asset at a specific price or higher. The lowest ask price is the "best ask" because it shows the least someone is willing to sell for right now.
* **Spread**: The spread is the difference between the best bid and the best ask. A smaller spread usually means the market is very active and liquid.
* **Trade Execution**: A trade occurs when a bid and an ask "cross" — that is, when a buyer is willing to pay a price that is greater than or equal to what a seller is asking for. Our engine's job is to spot these crosses and execute the trades instantly.

---

## ⚙️ How It Works: The Technical Architecture

The main challenge is finding the "best bid" and "best ask" instantly. Simply sorting a list of orders every time a new one arrives would be far too slow (`O(N log N)`). This engine uses a much more efficient design.

### Data Structures

1.  **The Two-Heap Model**: The core of the engine relies on two **Priority Queues (Heaps)**:
    * **Max-Heap for Bids**: All buy orders are stored here. A max-heap ensures the order with the **highest price** is always at the top, accessible in `O(1)` time.
    * **Min-Heap for Asks**: All sell orders are stored here. A min-heap ensures the order with the **lowest price** is always at the top, also accessible in `O(1)`.
    This two-heap structure allows us to instantly know the best bid and best ask at all times. Adding a new order is also very fast (`O(log N)`).

2.  **Hash Map for Fast Lookups**: A hash map (`std::unordered_map`) is used to store the authoritative state of every order, mapping each `order_id` to its `Order` object. This allows us to access or check the status of any order in constant time, `O(1)`.

3.  **Lazy Deletion for Cancellations**: Removing an order from the middle of a heap is very slow (`O(N)`). To handle cancellations efficiently, we use a technique called "lazy deletion." When a cancel request comes in, we don't touch the heaps. Instead, we look up the order in our hash map (an `O(1)` operation) and simply set its quantity to 0. Later, when this "canceled" order rises to the top of a heap, our matching logic sees its quantity is zero and just discards it.

### Algorithm Flow

1.  A new order is added via the `add_order` function.
2.  The order is stored in the hash map and pushed onto the correct heap (Bids or Asks).
3.  The `match_orders` function is immediately called.
4.  This function checks if the best bid price is `>=` the best ask price.
5.  If they cross, a trade is executed. The quantities are updated in the hash map, and any fully filled orders are removed from the heaps.
6.  The process repeats until the prices no longer cross.

---

## 📂 File Structure

* `main.cpp`: The driver program that reads commands from `input.txt` and operates the engine.
* `engine.h`: The header file declaring the `Order`, `Trade`, and `Engine` classes, along with the custom comparators for the heaps.
* `engine.cpp`: The implementation file containing all the logic for the `Engine` class methods.
* `input.txt`: A text file containing a sequence of test commands for the engine.

---

## 🚀 How to Compile and Run

1.  **Prerequisites**: You need a C++ compiler like `g++` installed.

2.  **Compile**: Open your terminal in the project directory and run the following command to compile all source files into a single executable named `main`:
    ```bash
    g++ main.cpp engine.cpp -o main
    ```

3.  **Run**: Execute the program with this command:
    ```bash
    ./main
    ```
    The program will read `input.txt` and print the executed trades to the console.

### Input File Format

The `input.txt` file accepts two types of commands, with values separated by commas:
* **Add Order**: `A,price,quantity,type` (where `type` is `B` for Bid or `S` for Ask).
    * *Example:* `A,101.5,50,S`
* **Cancel Order**: `C,order_id`
    * *Example:* `C,6`
