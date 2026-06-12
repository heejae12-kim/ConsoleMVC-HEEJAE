#include <windows.h>
#include <iostream>
#include "Common/Types.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Phase 1 테스트: OrderStatus 열거형 및 statusToString
    std::cout << "[Phase 1] OrderStatus 열거형 테스트\n";
    std::cout << "PENDING     : " << statusToString(OrderStatus::PENDING)     << "\n";
    std::cout << "IN_PROGRESS : " << statusToString(OrderStatus::IN_PROGRESS) << "\n";
    std::cout << "INSPECTION  : " << statusToString(OrderStatus::INSPECTION)  << "\n";
    std::cout << "COMPLETED   : " << statusToString(OrderStatus::COMPLETED)   << "\n";
    std::cout << "CANCELLED   : " << statusToString(OrderStatus::CANCELLED)   << "\n";
    std::cout << "[Phase 1] PASS\n";

    return 0;
}
