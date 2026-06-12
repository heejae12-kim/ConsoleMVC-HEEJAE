#include "Order.h"
#include <stdexcept>

Order::Order(int id, std::string_view sampleCode, int quantity,
             std::string_view requester, std::string_view dueDate)
    : m_orderId(id)
    , m_sampleCode(sampleCode)
    , m_quantity(quantity)
    , m_requester(requester)
    , m_dueDate(dueDate)
    , m_status(OrderStatus::PENDING)
{}

int                Order::getOrderId()    const { return m_orderId; }
const std::string& Order::getSampleCode() const { return m_sampleCode; }
int                Order::getQuantity()   const { return m_quantity; }
const std::string& Order::getRequester()  const { return m_requester; }
const std::string& Order::getDueDate()    const { return m_dueDate; }
OrderStatus        Order::getStatus()     const { return m_status; }

bool Order::canTransitionTo(OrderStatus next) const {
    if (m_status == OrderStatus::COMPLETED || m_status == OrderStatus::CANCELLED)
        return false;
    if (next == OrderStatus::CANCELLED)
        return true;
    switch (m_status) {
    case OrderStatus::PENDING:     return next == OrderStatus::IN_PROGRESS;
    case OrderStatus::IN_PROGRESS: return next == OrderStatus::INSPECTION;
    case OrderStatus::INSPECTION:  return next == OrderStatus::COMPLETED;
    default:                       return false;
    }
}

void Order::updateStatus(OrderStatus next) {
    if (!canTransitionTo(next))
        throw std::invalid_argument("유효하지 않은 상태 전이입니다.");
    m_status = next;
}
