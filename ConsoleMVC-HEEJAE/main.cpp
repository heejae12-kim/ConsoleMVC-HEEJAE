#include <windows.h>
#include <iostream>
#include <cassert>
#include "Common/Types.h"
#include "Model/Order.h"
#include "Model/Sample.h"
#include "Model/OrderRepository.h"
#include "View/MainView.h"
#include "View/OrderView.h"

static void testPhase1() {
    std::cout << "[Phase 1] OrderStatus 열거형 테스트\n";
    assert(statusToString(OrderStatus::PENDING)     == "접수대기");
    assert(statusToString(OrderStatus::IN_PROGRESS) == "생산중");
    assert(statusToString(OrderStatus::INSPECTION)  == "검사중");
    assert(statusToString(OrderStatus::COMPLETED)   == "완료");
    assert(statusToString(OrderStatus::CANCELLED)   == "취소");
    std::cout << "[Phase 1] PASS\n\n";
}

static void testPhase2() {
    std::cout << "[Phase 2] Model 계층 테스트\n";
    Order o(1, "SMP-001", 10, "홍길동", "2026-07-01");
    assert(o.getStatus() == OrderStatus::PENDING);
    o.updateStatus(OrderStatus::IN_PROGRESS);
    o.updateStatus(OrderStatus::INSPECTION);
    o.updateStatus(OrderStatus::COMPLETED);
    bool threw = false;
    try { o.updateStatus(OrderStatus::PENDING); } catch (...) { threw = true; }
    assert(threw);

    Sample s("LOT-001", 1, "식각");
    assert(!s.getInspectionResult().has_value());
    s.setInspectionResult(true);
    assert(s.getInspectionResult().value());

    OrderRepository repo;
    int id1 = repo.add(Order(0, "SMP-001", 10, "홍길동", "2026-07-01"));
    int id2 = repo.add(Order(0, "SMP-002", 5,  "이순신", "2026-08-01"));
    assert(repo.findAll().size() == 2);
    assert(repo.findById(id1).has_value());
    assert(!repo.findById(999).has_value());
    assert(repo.remove(id2));
    assert(repo.findAll().size() == 1);
    std::cout << "[Phase 2] PASS\n\n";
}

static void testPhase3() {
    std::cout << "[Phase 3] View 계층 출력 테스트\n";
    MainView::showHeader();
    MainView::showMessage("테스트 메시지입니다.");
    MainView::showError("테스트 에러 메시지입니다.");
    MainView::showSeparator();

    OrderRepository repo;
    repo.add(Order(0, "SMP-A01", 10, "홍길동", "2026-07-01"));
    repo.add(Order(0, "SMP-B02", 25, "이순신", "2026-08-15"));

    auto orders = repo.findAll();
    OrderView view;
    std::cout << "\n-- showOrderList --\n";
    view.showOrderList(orders);

    std::cout << "\n-- showOrder (단건) --\n";
    view.showOrder(orders[0]);

    view.showRegistered(3);
    view.showStatusChanged(1, OrderStatus::PENDING, OrderStatus::IN_PROGRESS);
    view.showCancelled(2);

    std::cout << "\n-- 빈 목록 --\n";
    view.showOrderList({});

    std::cout << "[Phase 3] PASS\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    testPhase1();
    testPhase2();
    testPhase3();

    return 0;
}
