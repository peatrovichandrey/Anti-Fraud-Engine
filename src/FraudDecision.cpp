#include "FraudDecision.hpp"

#include <utility>
#include <stdexcept>

FraudDecision::FraudDecision(
    std::string transactionId_,
    int riskScore,
    RiskLevel riskLevel,
    DecisionStatus status,
    std::vector<std::string> reasons
)
    : transactionId_(std::move(transactionId)),
      riskScore_(riskScore),
      riskLevel_(riskLevel),
      status_(status),
      reasons_(std::move(reasons))
{
    if (transactionId_.empty()) {
        throw std::invalid_argument("Empty transaction ID");
    }

    if (riskScore_ < 0 || riskScore_ > 100) {
        throw std::invalid_argument("Invalid risk score");
    }
}

const std::string&
FraudDecision::getTransactionId() const {
    return transactionId_;
}

int FraudDecision::getRiskScore() const {
    return riskScore_;
}

RiskLevel FraudDecision::getRiskLevel() const {
    return riskLevel_;
}

DecisionStatus FraudDecision::getStatus() const {
    return status_;
}

const std::vector<std::string>&
FraudDecision::getReasons() const {
    return reasons_;
}