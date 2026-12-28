#include <iostream>
#include "Transaction.hpp"
#include "UserProfile.hpp"

int main() {
    UserProfile user(
        "USER-001",
        "RU",
        std::chrono::system_clock::now()
    );

    Transaction transaction(
        "TX-001",
        user.getId(),
        250050,
        "RUB",
        "MERCHANT-001",
        "RU",
        std::chrono::system_clock::now()
    );

    if (transaction.getUserId() == user.getId()) {
        std::cout << "Transaction belongs to user\n";
    }

    return 0;
}