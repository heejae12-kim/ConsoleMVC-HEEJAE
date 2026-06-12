#pragma once
#include <unordered_map>
#include <vector>
#include <optional>
#include "Order.h"

class OrderRepository {
public:
    int                    add(const Order& order);
    std::optional<Order>   findById(int id) const;
    std::vector<Order>     findAll() const;
    std::vector<Order>     findByStatus(OrderStatus status) const;
    bool                   update(const Order& order);
    bool                   remove(int id);
    int                    nextId() const;

private:
    std::unordered_map<int, Order> m_store;
    int m_nextId = 1;
};
