#include "engine.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    Engine engine;

    std::ifstream input_file("test.txt");
    if (!input_file.is_open()) {
        std::cerr << "Error: Could not open input.txt" << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(input_file, line)) {
        std::stringstream ss(line);
        std::string command_part;
        std::vector<std::string> parts;
        
        while(std::getline(ss, command_part, ',')) {
            parts.push_back(command_part);
        }

        if (parts.empty()) continue;

        char command_type = parts[0][0];

        if (command_type == 'A') { // Add Order
            if (parts.size() != 4) continue;
            double price = std::stod(parts[1]);
            int quantity = std::stoi(parts[2]);
            bool is_bid = (parts[3][0] == 'B');
            engine.add_order(price, quantity, is_bid);
        } else if (command_type == 'C') { // Cancel Order
            if (parts.size() != 2) continue;
            int order_id = std::stoi(parts[1]);
            engine.cancel_order(order_id);
        }
    }

    return 0;
}