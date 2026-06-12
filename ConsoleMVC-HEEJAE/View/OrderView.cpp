#include "OrderView.h"
#include <iostream>
#include <iomanip>

OrderInputData OrderView::inputNewOrder() {
    OrderInputData data;
    std::cout << "시료 품목 코드: ";
    std::getline(std::cin, data.sampleCode);
    std::cout << "수량: ";
    std::cin >> data.quantity;
    std::cin.ignore();
    std::cout << "요청자: ";
    std::getline(std::cin, data.requester);
    std::cout << "납기일 (YYYY-MM-DD): ";
    std::getline(std::cin, data.dueDate);
    return data;
}

int OrderView::inputOrderId() {
    int id;
    std::cout << "주문 ID: ";
    std::cin >> id;
    std::cin.ignore();
    return id;
}

OrderStatus OrderView::inputNewStatus() {
    std::cout << "변경할 상태를 선택하세요:\n";
    std::cout << "  1. 생산중\n";
    std::cout << "  2. 검사중\n";
    std::cout << "  3. 완료\n";
    std::cout << "선택: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    switch (choice) {
    case 1:  return OrderStatus::IN_PROGRESS;
    case 2:  return OrderStatus::INSPECTION;
    case 3:  return OrderStatus::COMPLETED;
    default: return OrderStatus::PENDING;
    }
}

void OrderView::showOrder(const Order& o) {
    std::cout << "  [" << std::setw(3) << o.getOrderId() << "] "
              << std::setw(10) << std::left << o.getSampleCode()
              << " | 수량: " << std::setw(4) << o.getQuantity()
              << " | 요청: " << std::setw(6) << o.getRequester()
              << " | 납기: " << o.getDueDate()
              << " | 상태: " << statusToString(o.getStatus()) << "\n";
}

void OrderView::showOrderList(const std::vector<Order>& orders) {
    if (orders.empty()) {
        std::cout << "  등록된 주문이 없습니다.\n";
        return;
    }
    std::cout << "  ID  | 품목코드   | 수량 | 요청자 | 납기일     | 상태\n";
    std::cout << "  ----+------------+------+--------+------------+------\n";
    for (const auto& o : orders)
        showOrder(o);
}

void OrderView::showStatusChanged(int id, OrderStatus before, OrderStatus after) {
    std::cout << "[OK] 주문 #" << id << " 상태 변경: "
              << statusToString(before) << " -> " << statusToString(after) << "\n";
}

void OrderView::showCancelled(int id) {
    std::cout << "[OK] 주문 #" << id << " 취소 완료\n";
}

void OrderView::showRegistered(int id) {
    std::cout << "[OK] 주문 등록 완료 (ID: " << id << ")\n";
}
