#include "OrderRepository.h"
#include <algorithm>

int OrderRepository::add(const Order& order) {
    int id = m_nextId++;
    Order stored(id, order.getSampleCode(), order.getQuantity(),
                 order.getRequester(), order.getDueDate());
    m_store.emplace(id, stored);
    return id;
}

std::optional<Order> OrderRepository::findById(int id) const {
    auto it = m_store.find(id);
    if (it == m_store.end()) return std::nullopt;
    return it->second;
}

std::vector<Order> OrderRepository::findAll() const {
    std::vector<Order> result;
    result.reserve(m_store.size());
    for (const auto& [id, order] : m_store)
        result.push_back(order);
    return result;
}

std::vector<Order> OrderRepository::findByStatus(OrderStatus status) const {
    std::vector<Order> result;
    for (const auto& [id, order] : m_store)
        if (order.getStatus() == status)
            result.push_back(order);
    return result;
}

bool OrderRepository::update(const Order& order) {
    auto it = m_store.find(order.getOrderId());
    if (it == m_store.end()) return false;
    it->second = order;
    return true;
}

bool OrderRepository::remove(int id) {
    return m_store.erase(id) > 0;
}

int OrderRepository::nextId() const {
    return m_nextId;
}
