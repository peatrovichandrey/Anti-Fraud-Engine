#include <gtest/gtest.h>
#include <chrono>
#include <memory>
#include <stdexcept>

#include "FraudEngine.hpp"
#include "AmountRule.hpp"
#include "FrequencyRule.hpp"
#include "TestData.hpp"

using namespace std::chrono;

class FraudEngineTest : public ::testing::Test {
protected:
    TransactionRepository repository;
    RuleEngine rules;
    RiskScorer scorer{30, 70};
    FraudEngine engine{repository, rules, scorer};

    void SetUp() override {
        rules.addRule(std::make_unique<AmountRule>("RUB", 15000, 20));
        rules.addRule(std::make_unique<FrequencyRule>(minutes(10), 2, 15));
    }
};

TEST_F(FraudEngineTest, ProcessesAndStoresTransaction) {
    auto transaction = testdata::makeTransaction("TX-001", "USER-001", 20000);
    auto decision = engine.processTransaction(transaction);
    EXPECT_EQ(decision.getTransactionId(), transaction.getId());
    EXPECT_EQ(decision.getRiskScore(), 20);
    EXPECT_EQ(decision.getStatus(), DecisionStatus::Approved);
    EXPECT_EQ(repository.size(), 1u);
    EXPECT_TRUE(repository.contains(transaction.getId()));
}

TEST_F(FraudEngineTest, UsesPreviousHistory) {
    engine.processTransaction(testdata::makeTransaction("A", "USER-001", 10000, "RUB", testdata::fixedTime - minutes(2)));
    engine.processTransaction(testdata::makeTransaction("B", "USER-001", 10000, "RUB", testdata::fixedTime - minutes(1)));
    auto decision = engine.processTransaction(testdata::makeTransaction("C", "USER-001", 20000));
    EXPECT_EQ(decision.getRiskScore(), 35);
    EXPECT_EQ(decision.getStatus(), DecisionStatus::Review);
    EXPECT_EQ(decision.getReasons().size(), 2u);
    EXPECT_EQ(repository.size(), 3u);
}

TEST_F(FraudEngineTest, RejectsDuplicateTransaction) {
    auto transaction = testdata::makeTransaction();
    engine.processTransaction(transaction);
    EXPECT_THROW(engine.processTransaction(transaction), std::invalid_argument);
    EXPECT_EQ(repository.size(), 1u);
}

TEST_F(FraudEngineTest, NoStorageOnEvaluationFailure) {
    RuleEngine emptyRules;
    FraudEngine emptyEngine(repository, emptyRules, scorer);
    auto transaction = testdata::makeTransaction();
    EXPECT_THROW(emptyEngine.processTransaction(transaction), std::invalid_argument);
    EXPECT_FALSE(repository.contains(transaction.getId()));
    EXPECT_EQ(repository.size(), 0u);
}

TEST_F(FraudEngineTest, HistoryOfOtherUsersNotIncluded) {
    engine.processTransaction(testdata::makeTransaction("A", "USER-002", 10000, "RUB", testdata::fixedTime - minutes(2)));
    engine.processTransaction(testdata::makeTransaction("B", "USER-002", 10000, "RUB", testdata::fixedTime - minutes(1)));
    auto decision = engine.processTransaction(testdata::makeTransaction("C", "USER-001", 20000));
    EXPECT_EQ(decision.getRiskScore(), 20);
    EXPECT_EQ(repository.getByUserId("USER-001").size(), 1u);
    EXPECT_EQ(repository.getByUserId("USER-002").size(), 2u);
}
