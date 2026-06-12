#pragma once
#include <string>
#include "../Common/Types.h"

class Order {
public:
    Order(int id, std::string_view sampleCode, int quantity,
          std::string_view requester, std::string_view dueDate);

    int                getOrderId()    const;
    const std::string& getSampleCode() const;
    int                getQuantity()   const;
    const std::string& getRequester()  const;
    const std::string& getDueDate()    const;
    OrderStatus        getStatus()     const;

    bool canTransitionTo(OrderStatus next) const;
    void updateStatus(OrderStatus next);

private:
    int         m_orderId;
    std::string m_sampleCode;
    int         m_quantity;
    std::string m_requester;
    std::string m_dueDate;
    OrderStatus m_status;
};
