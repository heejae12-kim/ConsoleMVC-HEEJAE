#include <windows.h>
#include <iostream>
#include <cassert>
#include "Common/Types.h"
#include "Model/Order.h"
#include "Model/Sample.h"
#include "Model/OrderRepository.h"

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

    // Order 생성 및 getter
    Order o(1, "SMP-001", 10, "홍길동", "2026-07-01");
    assert(o.getOrderId()    == 1);
    assert(o.getSampleCode() == "SMP-001");
    assert(o.getQuantity()   == 10);
    assert(o.getRequester()  == "홍길동");
    assert(o.getDueDate()    == "2026-07-01");
    assert(o.getStatus()     == OrderStatus::PENDING);
    std::cout << "  Order 생성 OK\n";

    // 상태 전이 정상 케이스
    o.updateStatus(OrderStatus::IN_PROGRESS);
    assert(o.getStatus() == OrderStatus::IN_PROGRESS);
    o.updateStatus(OrderStatus::INSPECTION);
    assert(o.getStatus() == OrderStatus::INSPECTION);
    o.updateStatus(OrderStatus::COMPLETED);
    assert(o.getStatus() == OrderStatus::COMPLETED);
    std::cout << "  Order 상태 전이 OK\n";

    // 완료 후 추가 전이 불가
    bool threw = false;
    try { o.updateStatus(OrderStatus::PENDING); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    std::cout << "  완료 후 전이 차단 OK\n";

    // 취소 전이
    Order o2(2, "SMP-002", 5, "이순신", "2026-08-01");
    o2.updateStatus(OrderStatus::CANCELLED);
    assert(o2.getStatus() == OrderStatus::CANCELLED);
    std::cout << "  취소 전이 OK\n";

    // Sample 생성 및 검사결과
    Sample s("LOT-001", 1, "식각");
    assert(!s.getInspectionResult().has_value());
    s.setInspectionResult(true);
    assert(s.getInspectionResult().value() == true);
    std::cout << "  Sample 검사결과 OK\n";

    // OrderRepository CRUD
    OrderRepository repo;
    Order newOrder(0, "SMP-003", 20, "박지성", "2026-09-01");
    int id1 = repo.add(newOrder);
    int id2 = repo.add(Order(0, "SMP-004", 15, "김연아", "2026-09-15"));
    assert(id1 == 1);
    assert(id2 == 2);
    assert(repo.findAll().size() == 2);

    auto found = repo.findById(id1);
    assert(found.has_value());
    assert(found->getSampleCode() == "SMP-003");

    auto notFound = repo.findById(999);
    assert(!notFound.has_value());

    // update
    auto toUpdate = repo.findById(id1).value();
    toUpdate.updateStatus(OrderStatus::IN_PROGRESS);
    assert(repo.update(toUpdate));
    assert(repo.findById(id1)->getStatus() == OrderStatus::IN_PROGRESS);

    // findByStatus
    auto pending = repo.findByStatus(OrderStatus::PENDING);
    assert(pending.size() == 1);

    // remove
    assert(repo.remove(id2));
    assert(repo.findAll().size() == 1);
    assert(!repo.remove(999));

    std::cout << "  OrderRepository CRUD OK\n";
    std::cout << "[Phase 2] PASS\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    testPhase1();
    testPhase2();

    return 0;
}
