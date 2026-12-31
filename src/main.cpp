#include <iostream>
#include <chrono>
#include <memory>

#include "FraudEngine.hpp"
#include "AmountRule.hpp"
#include "FrequencyRule.hpp"
#include "Logger.hpp"

int main() {
    Logger logger(std::clog, LogLevel::Info);
    logger.log(LogLevel::Info, "Anti-Fraud Engine started");

    TransactionRepository repository;

    RuleEngine ruleEngine;
    ruleEngine.addRule(std::make_unique<AmountRule>("RUB", 15000, 20));
    ruleEngine.addRule(std::make_unique<FrequencyRule>(
        std::chrono::minutes(10), 2, 15
    ));

    RiskScorer scorer(30, 70);
    FraudEngine fraudEngine(repository, ruleEngine, scorer);

    auto now = std::chrono::system_clock::now();

    Transaction t1(
        "TX-001", "USER-001", 10000,
        "RUB", "M-001", "RU", now - std::chrono::hours(48)
    );

    Transaction t2(
        "TX-002", "USER-001", 20000,
        "RUB", "M-002", "RU", now
    );

    fraudEngine.processTransaction(t1);
    FraudDecision decision = fraudEngine.processTransaction(t2);

    std::cout << "Transaction: " << decision.getTransactionId() << '\n';
    std::cout << "Risk score: " << decision.getRiskScore() << '\n';
    std::cout << "Stored transactions: " << repository.size() << '\n';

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

    logger.log(LogLevel::Info, "Anti-Fraud Engine stopped");
    return 0;
}
