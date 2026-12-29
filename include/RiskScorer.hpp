#pragma once

#include <vector>

#include "Transaction.hpp"
#include "RuleResult.hpp"
#include "FraudDecision.hpp"

class RiskScorer {
private:
    int reviewThreshold_;
    int declineThreshold_;

public:
    RiskScorer(int reviewThreshold, int declineThreshold);

    FraudDecision calculate(
        const Transaction& transaction,
        const std::vector<RuleResult>& results
    ) const;
};
