#include "OrderController.h"
#include "../View/MainView.h"
#include <stdexcept>

OrderController::OrderController(OrderRepository& repo)
    : m_repo(repo)
{}

void OrderController::run() {
    MainView::showHeader();
    while (true) {
        int choice = MainView::showMenu();
        switch (choice) {
        case 1: handleRegister();     break;
        case 2: handleList();         break;
        case 3: handleChangeStatus(); break;
        case 4: handleCancel();       break;
        case 0:
            MainView::showMessage("시스템을 종료합니다.");
            return;
        default:
            MainView::showError("올바른 번호를 입력하세요.");
        }
    }
}

void OrderController::handleRegister() {
    auto input = m_view.inputNewOrder();
    Order newOrder(0, input.sampleCode, input.quantity,
                   input.requester, input.dueDate);
    int id = m_repo.add(newOrder);
    m_view.showRegistered(id);
}

void OrderController::handleList() {
    auto orders = m_repo.findAll();
    m_view.showOrderList(orders);
}

void OrderController::handleChangeStatus() {
    int id = m_view.inputOrderId();
    auto opt = m_repo.findById(id);
    if (!opt) {
        MainView::showError("해당 ID의 주문이 존재하지 않습니다.");
        return;
    }
    OrderStatus before = opt->getStatus();
    OrderStatus next   = m_view.inputNewStatus();
    try {
        opt->updateStatus(next);
        m_repo.update(*opt);
        m_view.showStatusChanged(id, before, next);
    } catch (const std::invalid_argument& e) {
        MainView::showError(e.what());
    }
}

void OrderController::handleCancel() {
    int id = m_view.inputOrderId();
    auto opt = m_repo.findById(id);
    if (!opt) {
        MainView::showError("해당 ID의 주문이 존재하지 않습니다.");
        return;
    }
    try {
        opt->updateStatus(OrderStatus::CANCELLED);
        m_repo.update(*opt);
        m_view.showCancelled(id);
    } catch (const std::invalid_argument& e) {
        MainView::showError(e.what());
    }
}
