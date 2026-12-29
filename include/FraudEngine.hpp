#pragma once

#include "TransactionRepository.hpp"
#include "RuleEngine.hpp"
#include "RiskScorer.hpp"
#include "FraudDecision.hpp"

class FraudEngine {
private:
    TransactionRepository& repository_;
    const RuleEngine& ruleEngine_;
    const RiskScorer& riskScorer_;

public:
    FraudEngine(
        TransactionRepository& repository,
        const RuleEngine& ruleEngine,
        const RiskScorer& riskScorer
    );

    FraudDecision processTransaction(
        const Transaction& transaction
    );
};
