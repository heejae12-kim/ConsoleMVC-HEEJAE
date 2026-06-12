#include "Sample.h"

Sample::Sample(std::string_view lotId, int orderId, std::string_view processStep)
    : m_lotId(lotId)
    , m_orderId(orderId)
    , m_processStep(processStep)
    , m_inspectionResult(std::nullopt)
{}

const std::string&  Sample::getLotId()            const { return m_lotId; }
int                 Sample::getOrderId()          const { return m_orderId; }
const std::string&  Sample::getProcessStep()      const { return m_processStep; }
std::optional<bool> Sample::getInspectionResult() const { return m_inspectionResult; }

void Sample::setInspectionResult(bool result) {
    m_inspectionResult = result;
}
