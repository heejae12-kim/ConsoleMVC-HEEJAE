#pragma once
#include <vector>
#include <string>
#include "../Model/Order.h"
#include "../Common/Types.h"

struct OrderInputData {
    std::string sampleCode;
    int         quantity;
    std::string requester;
    std::string dueDate;
};

class OrderView {
public:
    OrderInputData inputNewOrder();
    int            inputOrderId();
    OrderStatus    inputNewStatus();

    void showOrder(const Order& order);
    void showOrderList(const std::vector<Order>& orders);
    void showStatusChanged(int id, OrderStatus before, OrderStatus after);
    void showCancelled(int id);
    void showRegistered(int id);
};
