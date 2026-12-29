#include <gtest/gtest.h>
#include <chrono>
#include <stdexcept>

#include "Transaction.hpp"

TEST(TransactionTest, ValidTransaction) {
    auto now = std::chrono::system_clock::time_point{};

    Transaction transaction(
        "TX-001",
        "USER-001",
        10000,
        "RUB",
        "M-001",
        "RU",
        now
    );

    EXPECT_EQ(transaction.getId(), "TX-001");
    EXPECT_EQ(transaction.getUserId(), "USER-001");
    EXPECT_EQ(transaction.getAmountMinor(), 10000);
    EXPECT_EQ(transaction.getCurrency(), "RUB");
    EXPECT_EQ(transaction.getMerchantId(), "M-001");
    EXPECT_EQ(transaction.getCountry(), "RU");
    EXPECT_EQ(transaction.getTimestamp(), now);
}

TEST(TransactionTest, NegativeAmount) {
    auto now = std::chrono::system_clock::time_point{};

    EXPECT_THROW(
        Transaction(
            "TX-001",
            "USER-001",
            -1000,
            "RUB",
            "M-001",
            "RU",
            now
        ),
        std::invalid_argument
    );
}

TEST(TransactionTest, ZeroAmount) {
    EXPECT_THROW(Transaction("TX-001", "USER-001", 0, "RUB", "M-001", "RU", {}),
                 std::invalid_argument);
}

TEST(TransactionTest, EmptyTransactionId) {
    EXPECT_THROW(Transaction("", "USER-001", 100, "RUB", "M-001", "RU", {}),
                 std::invalid_argument);
}

TEST(TransactionTest, EmptyUserId) {
    EXPECT_THROW(Transaction("TX-001", "", 100, "RUB", "M-001", "RU", {}),
                 std::invalid_argument);
}

TEST(TransactionTest, InvalidCurrencyCode) {
    EXPECT_THROW(Transaction("TX-001", "USER-001", 100, "RU", "M-001", "RU", {}),
                 std::invalid_argument);
}

TEST(TransactionTest, EmptyMerchantId) {
    EXPECT_THROW(Transaction("TX-001", "USER-001", 100, "RUB", "", "RU", {}),
                 std::invalid_argument);
}

TEST(TransactionTest, InvalidCountryCode) {
    EXPECT_THROW(Transaction("TX-001", "USER-001", 100, "RUB", "M-001", "RUS", {}),
                 std::invalid_argument);
}
