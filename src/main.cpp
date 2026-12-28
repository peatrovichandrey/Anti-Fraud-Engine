#include <iostream>
#include <chrono>

#include "TransactionRepository.hpp"

int main() {
    TransactionRepository repository;

    auto now = std::chrono::system_clock::now();

    Transaction t1(
        "TX-001", "USER-001", 10000,
        "RUB", "M-001", "RU", now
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

    return 0;
}
