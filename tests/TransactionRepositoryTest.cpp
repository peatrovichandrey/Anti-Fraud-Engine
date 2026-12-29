#include <gtest/gtest.h>
#include <chrono>
#include <stdexcept>
#include <set>

#include "TransactionRepository.hpp"
#include "TestData.hpp"

using namespace std::chrono;

class TransactionRepositoryTest : public ::testing::Test {
protected:
    TransactionRepository repository;
    const system_clock::time_point now = testdata::fixedTime;

    void SetUp() override {
        ASSERT_TRUE(repository.add(testdata::makeTransaction(
            "TX-001", "USER-001", 10000, "RUB", now - hours(2))));
        ASSERT_TRUE(repository.add(testdata::makeTransaction(
            "TX-002", "USER-001", 20000, "RUB", now - minutes(30))));
        ASSERT_TRUE(repository.add(testdata::makeTransaction(
            "TX-003", "USER-002", 30000, "RUB", now - minutes(10))));
    }
};

TEST_F(TransactionRepositoryTest, Size) {
    EXPECT_EQ(repository.size(), 3u);
}

TEST_F(TransactionRepositoryTest, FindById) {
    auto result = repository.findById("TX-002");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->getId(), "TX-002");
    EXPECT_EQ(result->getUserId(), "USER-001");
    EXPECT_EQ(result->getAmountMinor(), 20000);
}

TEST_F(TransactionRepositoryTest, RejectDuplicate) {
    auto duplicate = testdata::makeTransaction("TX-001", "USER-002", 99999);
    EXPECT_FALSE(repository.add(duplicate));
    EXPECT_EQ(repository.size(), 3u);

    auto original = repository.findById("TX-001");
    ASSERT_TRUE(original.has_value());
    EXPECT_EQ(original->getAmountMinor(), 10000);
    EXPECT_EQ(original->getUserId(), "USER-001");
    EXPECT_EQ(repository.getByUserId("USER-001").size(), 2u);
    EXPECT_EQ(repository.getByUserId("USER-002").size(), 1u);
}

TEST_F(TransactionRepositoryTest, GetByUserId) {
    auto history = repository.getByUserId("USER-001");
    EXPECT_EQ(history.size(), 2u);
    std::set<std::string> ids;
    for (const auto& transaction : history) {
        EXPECT_EQ(transaction.getUserId(), "USER-001");
        ids.insert(transaction.getId());
    }
    const std::set<std::string> expected{"TX-001", "TX-002"};
    EXPECT_EQ(ids, expected);
}

TEST_F(TransactionRepositoryTest, TimeRange) {
    auto history = repository.getByUserIdBetween("USER-001", now - hours(2), now - minutes(30));
    ASSERT_EQ(history.size(), 1u);
    EXPECT_EQ(history[0].getId(), "TX-001");
}

TEST_F(TransactionRepositoryTest, MissingTransaction) {
    EXPECT_FALSE(repository.findById("UNKNOWN").has_value());
}

TEST_F(TransactionRepositoryTest, MissingUser) {
    EXPECT_TRUE(repository.getByUserId("UNKNOWN").empty());
    EXPECT_TRUE(repository.getByUserIdBetween("UNKNOWN", now - hours(2), now).empty());
}

TEST_F(TransactionRepositoryTest, InvalidTimeRange) {
    EXPECT_THROW(repository.getByUserIdBetween("USER-001", now, now - hours(1)),
                 std::invalid_argument);
}

TEST_F(TransactionRepositoryTest, Contains) {
    EXPECT_TRUE(repository.contains("TX-001"));
    EXPECT_FALSE(repository.contains("UNKNOWN"));
}

TEST_F(TransactionRepositoryTest, AddUpdatesIndex) {
    ASSERT_TRUE(repository.add(testdata::makeTransaction("TX-004", "USER-001")));
    EXPECT_EQ(repository.size(), 4u);
    EXPECT_EQ(repository.getByUserId("USER-001").size(), 3u);
    EXPECT_TRUE(repository.contains("TX-004"));
}

TEST_F(TransactionRepositoryTest, EmptyTimeRange) {
    EXPECT_TRUE(repository.getByUserIdBetween("USER-001", now, now).empty());
}

TEST(TransactionRepositoryEmptyTest, InitiallyEmpty) {
    TransactionRepository repository;
    EXPECT_EQ(repository.size(), 0u);
    EXPECT_FALSE(repository.contains("TX-001"));
    EXPECT_TRUE(repository.getByUserId("USER-001").empty());
}
