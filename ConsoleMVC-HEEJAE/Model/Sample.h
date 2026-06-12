#pragma once
#include <string>
#include <optional>

class Sample {
public:
    Sample(std::string_view lotId, int orderId, std::string_view processStep);

    const std::string&      getLotId()            const;
    int                     getOrderId()          const;
    const std::string&      getProcessStep()      const;
    std::optional<bool>     getInspectionResult() const;

    void setInspectionResult(bool result);

private:
    std::string         m_lotId;
    int                 m_orderId;
    std::string         m_processStep;
    std::optional<bool> m_inspectionResult;
};
