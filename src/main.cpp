#include <iostream>
#include "Transaction.hpp"

int main() {
    Transaction transaction(
        "TX-001",
        "USER-001",
        250050,
        "RUB",
        "MERCHANT-001",
        "RU",
        std::chrono::system_clock::now()
    );

    std::cout << "Transaction ID: "
              << transaction.getId() << '\n';

    std::cout << "User ID: "
              << transaction.getUserId() << '\n';

    std::cout << "Amount (minor units): "
              << transaction.getAmountMinor() << '\n';

    std::cout << "Currency: "
              << transaction.getCurrency() << '\n';

    return 0;
}