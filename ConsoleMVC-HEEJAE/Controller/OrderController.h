#pragma once
#include "../Model/OrderRepository.h"
#include "../View/OrderView.h"

class OrderController {
public:
    explicit OrderController(OrderRepository& repo);
    void run();

private:
    void handleRegister();
    void handleList();
    void handleChangeStatus();
    void handleCancel();

    OrderRepository& m_repo;
    OrderView        m_view;
};
