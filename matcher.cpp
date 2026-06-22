#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <list>
#include <algorithm>
#include <cstdint>

using namespace std;

enum Side { BUY, SELL };

struct Order {
    uint64_t id;
    Side side;
    int64_t price;
    uint32_t qty;
};

struct Level {
    int64_t price;
    uint32_t vol = 0;
    list<Order> orders;
};

class OrderBook {
private:
    map<int64_t, Level, greater<int64_t>> bids;
    map<int64_t, Level, less<int64_t>> asks;

    struct Entry {
        list<Order>::iterator it;
        Level* level;
    };
    unordered_map<uint64_t, Entry> lookup;

public:
    void process(Order order) {
        if (order.qty == 0) return;

        if (order.side == BUY) {
            while (!asks.empty() && order.qty > 0 && asks.begin()->first <= order.price) {
                auto& level = asks.begin()->second;
                while (!level.orders.empty() && order.qty > 0) {
                    auto& resting = level.orders.front();
                    uint32_t match_qty = min(order.qty, resting.qty);
                    
                    cout << "[TRADE] " << order.id << " matched with " << resting.id 
                         << " | Qty: " << match_qty << " @ " << (resting.price / 10000.0) << '\n';
                    
                    order.qty -= match_qty;
                    resting.qty -= match_qty;
                    level.vol -= match_qty;

                    if (resting.qty == 0) {
                        lookup.erase(resting.id);
                        level.orders.pop_front();
                    }
                }
                if (level.orders.empty()) {
                    asks.erase(asks.begin());
                }
            }
            if (order.qty > 0) {
                auto& level = bids[order.price];
                level.price = order.price;
                level.vol += order.qty;
                level.orders.push_back(order);
                lookup[order.id] = { prev(level.orders.end()), &level };
            }
        } else {
            while (!bids.empty() && order.qty > 0 && bids.begin()->first >= order.price) {
                auto& level = bids.begin()->second;
                while (!level.orders.empty() && order.qty > 0) {
                    auto& resting = level.orders.front();
                    uint32_t match_qty = min(order.qty, resting.qty);
                    
                    cout << "[TRADE] " << order.id << " matched with " << resting.id 
                         << " | Qty: " << match_qty << " @ " << (resting.price / 10000.0) << '\n';
                    
                    order.qty -= match_qty;
                    resting.qty -= match_qty;
                    level.vol -= match_qty;

                    if (resting.qty == 0) {
                        lookup.erase(resting.id);
                        level.orders.pop_front();
                    }
                }
                if (level.orders.empty()) {
                    bids.erase(bids.begin());
                }
            }
            if (order.qty > 0) {
                auto& level = asks[order.price];
                level.price = order.price;
                level.vol += order.qty;
                level.orders.push_back(order);
                lookup[order.id] = { prev(level.orders.end()), &level };
            }
        }
    }

    void cancel(uint64_t id) {
        auto it = lookup.find(id);
        if (it == lookup.end()) return;

        auto entry = it->second;
        entry.level->vol -= entry.it->qty;
        entry.level->orders.erase(entry.it);

        if (entry.level->orders.empty()) {
            bids.erase(entry.level->price);
            asks.erase(entry.level->price);
        }
        lookup.erase(it);
        cout << "[CANCEL] Order " << id << '\n';
    }
};

int main() {
    OrderBook ob;
    uint64_t id;
    int side_input;
    int64_t price;
    uint32_t qty;

    while (cin >> id >> side_input >> price >> qty) {
        Side side = (side_input == 0) ? BUY : SELL;
        ob.process({id, side, price, qty});
    }
    return 0;
}