#pragma once
#include <string>

enum class OrderStatus {
    PENDING,
    IN_PROGRESS,
    INSPECTION,
    COMPLETED,
    CANCELLED
};

inline std::string statusToString(OrderStatus status) {
    switch (status) {
    case OrderStatus::PENDING:     return "접수대기";
    case OrderStatus::IN_PROGRESS: return "생산중";
    case OrderStatus::INSPECTION:  return "검사중";
    case OrderStatus::COMPLETED:   return "완료";
    case OrderStatus::CANCELLED:   return "취소";
    default:                       return "알수없음";
    }
}
