#include <iostream>
#include <chrono>
#include <memory>

#include "TransactionRepository.hpp"
#include "AmountRule.hpp"
#include "FrequencyRule.hpp"
#include "RuleEngine.hpp"
#include "RiskScorer.hpp"

int main() {
    TransactionRepository repository;

    auto now = std::chrono::system_clock::now();

    Transaction t1(
        "TX-001", "USER-001", 10000,
        "RUB", "M-001", "RU", now - std::chrono::hours(48)
    );

    Transaction t2(
        "TX-002", "USER-001", 20000,
        "RUB", "M-002", "RU", now
    );

    Transaction t3(
        "TX-003", "USER-002", 30000,
        "RUB", "M-003", "RU", now
    );

    repository.add(t1);
    repository.add(t2);
    repository.add(t3);

    std::cout << "Total: " << repository.size() << '\n';

    auto result = repository.findById("TX-002");

    if (result) {
        std::cout << "Found: " << result->getId() << '\n';
    }

    auto history = repository.getByUserId("USER-001");

    std::cout << "User transactions: " << history.size() << '\n';

    for (const auto& transaction : history) {
        std::cout << transaction.getId() << '\n';
    }

    auto recentTransactions = repository.getByUserIdBetween(
        "USER-001",
        now - std::chrono::hours(24),
        now + std::chrono::seconds(1)
    );

    std::cout << "Recent transactions: " << recentTransactions.size() << '\n';
    RuleEngine engine;

    engine.addRule(std::make_unique<AmountRule>("RUB", 15000, 20));
    engine.addRule(std::make_unique<FrequencyRule>(
        std::chrono::minutes(10), 2, 15
    ));

    auto previousHistory = repository.getByUserIdBetween(
        t2.getUserId(),
        std::chrono::system_clock::time_point::min(),
        t2.getTimestamp()
    );

    auto results = engine.evaluateAll(t2, previousHistory);

    RiskScorer scorer(30, 70);
    FraudDecision decision = scorer.calculate(t2, results);

    std::cout << "Transaction: " << decision.getTransactionId() << '\n';
    std::cout << "Total risk: " << decision.getRiskScore() << '\n';

    switch (decision.getStatus()) {
        case DecisionStatus::Approved:
            std::cout << "Decision: APPROVED\n";
            break;
        case DecisionStatus::Review:
            std::cout << "Decision: REVIEW\n";
            break;
        case DecisionStatus::Declined:
            std::cout << "Decision: DECLINED\n";
            break;
    }

    for (const auto& reason : decision.getReasons()) {
        std::cout << reason << '\n';
    }

    return 0;
}
