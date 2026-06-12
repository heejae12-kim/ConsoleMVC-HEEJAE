# 반도체 시료 생산 주문 관리 시스템 — MVC 스켈레톤 POC

## 프로젝트 목표

반도체 시료(Sample)의 생산 주문을 체계적으로 관리하는 C++ 콘솔 앱을 **MVC 패턴 스켈레톤** 형태로 구현한다.
이 POC는 역할 분리(Model / Controller / View)의 구조 검증을 목적으로 한다.

- **언어**: C++20
- **빌드**: Visual Studio 2022, MSVC v145, x64
- **형태**: Console Application (Windows)
- **솔루션**: `ConsoleMVC-HEEJAE.slnx`

---

## 디렉터리 및 파일 구조

```
ConsoleMVC-HEEJAE/
├── Model/
│   ├── Order.h / Order.cpp          # 주문 엔티티 + 비즈니스 규칙
│   ├── Sample.h / Sample.cpp        # 시료 엔티티
│   └── OrderRepository.h / .cpp     # in-memory 데이터 저장소
├── View/
│   ├── MainView.h / MainView.cpp    # 메인 메뉴 출력
│   └── OrderView.h / OrderView.cpp  # 주문 관련 입출력 화면
├── Controller/
│   └── OrderController.h / .cpp    # 입력 처리, Model↔View 연결
├── Common/
│   └── Types.h                      # 공통 열거형·타입 정의
└── main.cpp                         # 진입점
```

소스 파일을 추가할 때마다 `.vcxproj`의 `<ItemGroup>`에 `<ClCompile>` / `<ClInclude>` 항목을 등록한다.

---

## MVC 역할 분리 원칙

### Model
- 도메인 데이터(엔티티)와 비즈니스 규칙만 담당한다.
- View / Controller 헤더를 `#include` 하지 않는다.
- Repository는 Model 계층에 속하며 컬렉션 CRUD를 책임진다.

### View
- 콘솔 **출력 전용** 클래스다. `std::cin` / `std::cout`을 View에서만 사용한다.
- 비즈니스 로직, 상태 변경 코드를 포함하지 않는다.
- 입력값을 받아 그대로 반환하고 유효성 검사는 Controller에게 위임한다.

### Controller
- 사용자 입력 흐름을 제어하고 Model과 View를 연결한다.
- Model 객체를 직접 생성·조회·변경하고, 결과를 View에 넘겨 출력시킨다.
- 하나의 Controller가 여러 View 메서드를 호출할 수 있다.

---

## 도메인 모델

### OrderStatus (Common/Types.h)
```cpp
enum class OrderStatus { PENDING, IN_PROGRESS, INSPECTION, COMPLETED, CANCELLED };
```

### Order (Model/Order.h)
| 필드 | 타입 | 설명 |
|------|------|------|
| `m_orderId` | `int` | 고유 주문 번호 |
| `m_sampleCode` | `std::string` | 시료 품목 코드 |
| `m_quantity` | `int` | 주문 수량 |
| `m_requester` | `std::string` | 요청자명 |
| `m_dueDate` | `std::string` | 납기일 (YYYY-MM-DD) |
| `m_status` | `OrderStatus` | 현재 주문 상태 |

### Sample (Model/Sample.h)
| 필드 | 타입 | 설명 |
|------|------|------|
| `m_lotId` | `std::string` | LOT 번호 |
| `m_orderId` | `int` | 연결된 주문 ID |
| `m_processStep` | `std::string` | 현재 공정 단계 |
| `m_inspectionResult` | `std::optional<bool>` | 검사 결과 (미검사면 nullopt) |

---

## 구현 스켈레톤 패턴

각 클래스는 아래 패턴을 따른다.

### Model 엔티티
```cpp
// 생성자에서 모든 필드 초기화
// getter는 const 메서드
// 상태 전이 메서드는 유효성 검사 후 변경
```

### Repository
```cpp
// std::vector<Order> 또는 std::unordered_map<int, Order> 로 저장
// add / findById / findAll / update / remove 메서드 제공
// 조회 실패 시 std::optional<Order> 반환
```

### View
```cpp
// 정적(static) 메서드 또는 인스턴스 메서드로 구성
// 출력: void showXxx(const Data&)
// 입력: ReturnType inputXxx()
```

### Controller
```cpp
// Repository와 View를 멤버로 보유
// run() 또는 handleXxx() 메서드로 흐름 제어
// try-catch로 예외 경계 처리
```

---

## 메인 메뉴 흐름

```
=== 반도체 시료 생산 주문 관리 시스템 ===
1. 주문 등록
2. 주문 목록 조회
3. 주문 상태 변경
4. 주문 취소
0. 종료
```

`main.cpp` → `MainView::showMenu()` → `OrderController::run()` 순으로 호출한다.

---

## 코딩 규칙

- 멤버 변수: `m_` 접두사 + camelCase (`m_orderId`)
- 클래스명: PascalCase (`OrderController`)
- 메서드명: camelCase (`findById`, `updateStatus`)
- 열거형: `enum class` + UPPER_SNAKE_CASE 값
- raw pointer 금지 — `std::unique_ptr` / `std::shared_ptr` 사용
- 읽기 전용 문자열 파라미터는 `std::string_view`

---

## 한글 콘솔 출력 설정

`main.cpp` 상단에 반드시 추가한다.

```cpp
#include <windows.h>
// ...
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // ...
}
```

---

## 작업 순서 (POC 단계)

1. `Common/Types.h` — `OrderStatus` 열거형 정의
2. `Model/Order.h/.cpp` — 엔티티 구현
3. `Model/Sample.h/.cpp` — 엔티티 구현
4. `Model/OrderRepository.h/.cpp` — in-memory CRUD 구현
5. `View/MainView.h/.cpp` — 메뉴 출력
6. `View/OrderView.h/.cpp` — 주문 입출력 화면
7. `Controller/OrderController.h/.cpp` — 흐름 제어
8. `main.cpp` — 부트스트랩 연결
9. `.vcxproj` `<ItemGroup>` 에 전체 파일 등록
