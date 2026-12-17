#include <iostream>
#include <map>
#include <deque>
#include <string>
#include <algorithm>

struct Order {
    int id;
    std::string side;   // "BUY" or "SELL"
    double price;
    int quantity;
};

class OrderBook {
private:
    std::map<double, std::deque<Order>, std::greater<double>> bids;
    std::map<double, std::deque<Order>> asks;

public:
    void addOrder(int id, const std::string& side, double price, int quantity) {
        Order order{id, side, price, quantity};
        if (side == "BUY") {
            bids[price].push_back(order);
        } else {
            asks[price].push_back(order);
        }
        matchOrders();
    }

    void matchOrders() {
        while (!bids.empty() && !asks.empty()) {
            auto bestBidIt = bids.begin();
            auto bestAskIt = asks.begin();

            if (bestBidIt->first < bestAskIt->first) break;

            Order& buyOrder = bestBidIt->second.front();
            Order& sellOrder = bestAskIt->second.front();

            int matchedQty = std::min(buyOrder.quantity, sellOrder.quantity);
            double execPrice = sellOrder.price;

            std::cout << "[TRADE EXECUTED] Qty: " << matchedQty 
                      << " @ INR " << execPrice 
                      << " (Buy ID #" << buyOrder.id << " vs Sell ID #" << sellOrder.id << ")\n";

            buyOrder.quantity -= matchedQty;
            sellOrder.quantity -= matchedQty;

            if (buyOrder.quantity == 0) bestBidIt->second.pop_front();
            if (sellOrder.quantity == 0) bestAskIt->second.pop_front();
            if (bestBidIt->second.empty()) bids.erase(bestBidIt);
            if (bestAskIt->second.empty()) asks.erase(bestAskIt);
        }
    }

    void printTopOfBook() const {
        std::cout << "\n--- NIFTY Futures Top of Order Book ---\n";
        if (!asks.empty()) {
            std::cout << "Best Ask : INR " << asks.begin()->first 
                      << " (" << asks.begin()->second.front().quantity << " qty)\n";
        }
        if (!bids.empty()) {
            std::cout << "Best Bid : INR " << bids.begin()->first 
                      << " (" << bids.begin()->second.front().quantity << " qty)\n";
        }
        if (!bids.empty() && !asks.empty()) {
            std::cout << "Spread   : INR " << (asks.begin()->first - bids.begin()->first) << "\n";
        }
        std::cout << "---------------------------------------\n\n";
    }
};

int main() {
    OrderBook niftyBook;

    // 1. Resting Limit Orders added to the book
    niftyBook.addOrder(101, "SELL", 24010.0, 50);
    niftyBook.addOrder(102, "SELL", 24005.0, 75);
    niftyBook.addOrder(103, "BUY",  23995.0, 100);
    niftyBook.addOrder(104, "BUY",  24000.0, 50);
    niftyBook.printTopOfBook();

    // 2. Incoming Aggressive Buy Order sweeps Best Ask (24005) and partially fills 24010
    std::cout << "Incoming Aggressive BUY Order: 100 qty @ INR 24010.0...\n";
    niftyBook.addOrder(105, "BUY", 24010.0, 100);
    niftyBook.printTopOfBook();

    return 0;
}
