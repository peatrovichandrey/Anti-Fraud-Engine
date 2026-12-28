#include <iostream>
#include <chrono>

#include "TransactionRepository.hpp"
#include "AmountRule.hpp"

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
    AmountRule amountRule("RUB", 15000, 20);

RuleResult ruleResult = amountRule.evaluate(t2, {});

std::cout << "Rule: " << ruleResult.ruleName << '\n';

std::cout << "Triggered: "
          << std::boolalpha
          << ruleResult.triggered << '\n';

std::cout << "Risk points: "
          << ruleResult.riskPoints << '\n';

std::cout << "Reason: "
          << ruleResult.reason << '\n';

    return 0;
}
