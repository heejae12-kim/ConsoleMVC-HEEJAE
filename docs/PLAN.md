# 구현 계획 — 반도체 시료 생산 주문 관리 시스템 (MVC POC)

## 목표 요약

C++20 콘솔 앱으로 MVC 스켈레톤을 구축하고, 주문·시료 데이터의 CRUD 흐름이 **Model → Controller → View** 단방향으로 동작함을 검증한다.

---

## 전체 구조 다이어그램

```
┌─────────────────────────────────────────────────────────┐
│                        main.cpp                         │
│   SetConsoleOutputCP(CP_UTF8)                           │
│   OrderController controller(repo)                      │
│   controller.run()                                      │
└───────────────────┬─────────────────────────────────────┘
                    │ run()
                    ▼
┌───────────────────────────────────────┐
│           OrderController             │  ← Controller 계층
│  - OrderRepository& m_repo            │
│  - OrderView m_view                   │
│                                       │
│  run()          handleRegister()      │
│  handleList()   handleChangeStatus()  │
│  handleCancel()                       │
└──────────┬─────────────┬─────────────┘
           │ CRUD        │ show/input
           ▼             ▼
┌──────────────┐   ┌──────────────────┐
│OrderRepository│   │   OrderView      │  ← View 계층
│  (in-memory) │   │  MainView        │
│              │   │                  │
│ add()        │   │ showMenu()       │
│ findById()   │   │ showOrderList()  │
│ findAll()    │   │ inputOrder()     │
│ update()     │   │ showResult()     │
│ remove()     │   └──────────────────┘
└──────┬───────┘
       │ owns
       ▼
┌──────────────┐
│  Order       │  ← Model 계층
│  Sample      │
│  Types.h     │
└──────────────┘
```

---

## 단계별 구현 계획

### Phase 1 — 공통 기반 (Common)

**파일**: `Common/Types.h`

**구현 내용**
```
- OrderStatus 열거형: PENDING / IN_PROGRESS / INSPECTION / COMPLETED / CANCELLED
- statusToString(OrderStatus) 헬퍼 함수 선언
- 프로젝트 전역 상수 (MAX_ORDER_ID 등)
```

**완료 기준**: 다른 계층이 `#include "Common/Types.h"` 만으로 상태값을 사용할 수 있다.

---

### Phase 2 — Model 계층

#### 2-1. `Model/Order.h` / `Order.cpp`

```
필드
  int          m_orderId        (자동 증가 ID)
  string       m_sampleCode     (시료 품목 코드)
  int          m_quantity        (수량)
  string       m_requester      (요청자)
  string       m_dueDate        (납기일 YYYY-MM-DD)
  OrderStatus  m_status         (초기값: PENDING)

메서드
  Order(int id, string_view code, int qty, string_view req, string_view due)
  getter×6  (모두 const)
  bool canTransitionTo(OrderStatus next) const   ← 상태 전이 유효성
  void updateStatus(OrderStatus next)             ← 유효하지 않으면 throw
```

#### 2-2. `Model/Sample.h` / `Sample.cpp`

```
필드
  string          m_lotId
  int             m_orderId
  string          m_processStep
  optional<bool>  m_inspectionResult    (nullopt = 미검사)

메서드
  Sample(string_view lot, int orderId, string_view step)
  getter×4  (모두 const)
  void setInspectionResult(bool result)
```

#### 2-3. `Model/OrderRepository.h` / `OrderRepository.cpp`

```
저장소: unordered_map<int, Order>  m_store
자동 ID: int m_nextId = 1

메서드
  int  add(Order order)                      → 할당된 ID 반환
  optional<Order>  findById(int id) const
  vector<Order>    findAll() const
  vector<Order>    findByStatus(OrderStatus) const
  bool update(const Order& order)
  bool remove(int id)
```

**완료 기준**: `OrderRepository` 단독으로 add→findAll→update→remove 흐름이 동작한다.

---

### Phase 3 — View 계층

#### 3-1. `View/MainView.h` / `MainView.cpp`

```
static void showHeader()
static int  showMenu()          → 선택 번호 반환
static void showMessage(string_view msg)
static void showError(string_view msg)
```

#### 3-2. `View/OrderView.h` / `OrderView.cpp`

```
입력 메서드 (Controller 가 호출, 원시 값만 반환)
  OrderInputData inputNewOrder()   → {sampleCode, quantity, requester, dueDate}
  int            inputOrderId()
  OrderStatus    inputNewStatus()

출력 메서드 (const 데이터만 받아 출력)
  void showOrder(const Order& order)
  void showOrderList(const vector<Order>& orders)
  void showStatusChanged(int id, OrderStatus before, OrderStatus after)
  void showCancelled(int id)
```

> **규칙**: View 메서드 내부에 `if / 비즈니스 조건` 없음. 받은 데이터를 형식에 맞게 출력만 한다.

---

### Phase 4 — Controller 계층

**파일**: `Controller/OrderController.h` / `OrderController.cpp`

```
멤버
  OrderRepository& m_repo    (외부에서 주입 — DI)
  OrderView        m_view

메서드 흐름

  run()
    └─ while(true)
         MainView::showMenu() → choice
         switch(choice)
           1 → handleRegister()
           2 → handleList()
           3 → handleChangeStatus()
           4 → handleCancel()
           0 → break

  handleRegister()
    input  ← m_view.inputNewOrder()
    order  = Order(m_repo.nextId(), input...)
    id     = m_repo.add(order)
    m_view.showMessage("주문 등록 완료 [ID:" + id + "]")

  handleList()
    orders ← m_repo.findAll()
    m_view.showOrderList(orders)

  handleChangeStatus()
    id      ← m_view.inputOrderId()
    opt     ← m_repo.findById(id)
    if !opt → m_view.showError("주문 없음") / return
    before  = opt->getStatus()
    next    ← m_view.inputNewStatus()
    opt->updateStatus(next)          ← throw 가능
    m_repo.update(*opt)
    m_view.showStatusChanged(id, before, next)

  handleCancel()
    id  ← m_view.inputOrderId()
    opt ← m_repo.findById(id)
    if !opt → m_view.showError("주문 없음") / return
    opt->updateStatus(OrderStatus::CANCELLED)
    m_repo.update(*opt)
    m_view.showCancelled(id)
```

**완료 기준**: 메뉴 → 등록 → 조회 → 상태 변경 → 취소의 전체 흐름이 콘솔에서 동작한다.

---

### Phase 5 — 진입점 연결

**파일**: `main.cpp`

```cpp
#include <windows.h>
#include "Model/OrderRepository.h"
#include "Controller/OrderController.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    OrderRepository repo;
    OrderController controller(repo);
    controller.run();
    return 0;
}
```

---

### Phase 6 — 프로젝트 파일 등록

`.vcxproj` `<ItemGroup>` 에 모든 `.cpp` / `.h` 를 `<ClCompile>` / `<ClInclude>` 로 등록한다.

```xml
<ItemGroup>
  <ClCompile Include="main.cpp" />
  <ClCompile Include="Model\Order.cpp" />
  <ClCompile Include="Model\Sample.cpp" />
  <ClCompile Include="Model\OrderRepository.cpp" />
  <ClCompile Include="View\MainView.cpp" />
  <ClCompile Include="View\OrderView.cpp" />
  <ClCompile Include="Controller\OrderController.cpp" />
</ItemGroup>
<ItemGroup>
  <ClInclude Include="Common\Types.h" />
  <ClInclude Include="Model\Order.h" />
  <ClInclude Include="Model\Sample.h" />
  <ClInclude Include="Model\OrderRepository.h" />
  <ClInclude Include="View\MainView.h" />
  <ClInclude Include="View\OrderView.h" />
  <ClInclude Include="Controller\OrderController.h" />
</ItemGroup>
```

---

## 의존성 규칙 요약

```
main.cpp
  ↓ includes
Controller  →  Model (Repository, Order, Sample)
            →  View  (MainView, OrderView)

View        →  Model (Order, Sample — 읽기 전용)
            →  Common/Types.h

Model       →  Common/Types.h 만
            ×  View / Controller 참조 금지
```

---

## 상태 전이 규칙

```
PENDING → IN_PROGRESS → INSPECTION → COMPLETED
   ↘                                    ↗
    ──────────────────────────────────
    모든 상태에서 CANCELLED 로 전이 가능
    COMPLETED / CANCELLED 에서 다른 상태로 전이 불가
```

`Order::canTransitionTo()` 에서 위 규칙을 검사하고, 위반 시 `std::invalid_argument` 를 던진다.

---

## 파일 생성 순서

| 순서 | 파일 | 비고 |
|------|------|------|
| 1 | `Common/Types.h` | 의존 없음, 먼저 작성 |
| 2 | `Model/Order.h/.cpp` | Types.h 의존 |
| 3 | `Model/Sample.h/.cpp` | Types.h 의존 |
| 4 | `Model/OrderRepository.h/.cpp` | Order.h 의존 |
| 5 | `View/MainView.h/.cpp` | Types.h 의존 |
| 6 | `View/OrderView.h/.cpp` | Order.h, Types.h 의존 |
| 7 | `Controller/OrderController.h/.cpp` | 모든 Model + View 의존 |
| 8 | `main.cpp` | Controller 의존 |
| 9 | `.vcxproj` 등록 | 빌드 확인 |
