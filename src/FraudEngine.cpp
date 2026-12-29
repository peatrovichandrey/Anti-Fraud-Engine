#include "FraudEngine.hpp"

#include <chrono>
#include <stdexcept>

FraudEngine::FraudEngine(
    TransactionRepository& repository,
    const RuleEngine& ruleEngine,
    const RiskScorer& riskScorer
)
    : repository_(repository),
      ruleEngine_(ruleEngine),
      riskScorer_(riskScorer)
{
}

FraudDecision FraudEngine::processTransaction(
    const Transaction& transaction
) {
    if (repository_.contains(transaction.getId())) {
        throw std::invalid_argument("Transaction already exists");
    }

    auto history = repository_.getByUserIdBetween(
        transaction.getUserId(),
        std::chrono::system_clock::time_point::min(),
        transaction.getTimestamp()
    );

    auto results = ruleEngine_.evaluateAll(transaction, history);

    FraudDecision decision = riskScorer_.calculate(transaction, results);

    if (!repository_.add(transaction)) {
        throw std::logic_error("Failed to store transaction");
    }

    return decision;
}
