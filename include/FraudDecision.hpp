#pragma once

#include <string>
#include <vector>

#include "RiskLevel.hpp"
#include "DecisionStatus.hpp"

class FraudDecision {
private:
    std::string transactionId_;
    int riskScore_;
    RiskLevel riskLevel_;
    DecisionStatus status_;
    std::vector<std::string> reasons_;

public:
    FraudDecision(
        std::string transactionId,
        int riskScore,
        RiskLevel riskLevel,
        DecisionStatus status,
        std::vector<std::string> reasons
    );

    const std::string& getTransactionId() const;

    int getRiskScore() const;

    RiskLevel getRiskLevel() const;

    DecisionStatus getStatus() const;

    const std::vector<std::string>& getReasons() const;
};