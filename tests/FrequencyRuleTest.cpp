#include <gtest/gtest.h>
#include <chrono>
#include <stdexcept>

#include "FrequencyRule.hpp"
#include "TestData.hpp"

using namespace std::chrono;

class FrequencyRuleTest : public ::testing::Test {
protected:
    const system_clock::time_point now = testdata::fixedTime;
    FrequencyRule rule{minutes(10), 2, 15};
    Transaction current = testdata::makeTransaction("CURRENT", "USER-001", 10000, "RUB", now);

    Transaction previous(std::string id, system_clock::duration age,
                         std::string user = "USER-001") const {
        return testdata::makeTransaction(std::move(id), std::move(user), 10000, "RUB", now - age);
    }
};

TEST_F(FrequencyRuleTest, EmptyHistory) {
    auto result = rule.evaluate(current, {});
    EXPECT_FALSE(result.triggered);
    EXPECT_EQ(result.riskPoints, 0);
}

TEST_F(FrequencyRuleTest, EnoughPreviousTransactions) {
    auto result = rule.evaluate(current, {previous("A", minutes(1)), previous("B", minutes(2))});
    EXPECT_EQ(result.ruleName, "FrequencyRule");
    EXPECT_TRUE(result.triggered);
    EXPECT_EQ(result.riskPoints, 15);
    EXPECT_FALSE(result.reason.empty());
}

TEST_F(FrequencyRuleTest, StartBoundaryIncluded) {
    auto result = rule.evaluate(current, {previous("A", minutes(10)), previous("B", seconds(1))});
    EXPECT_TRUE(result.triggered);
}

TEST_F(FrequencyRuleTest, BeforeWindowExcluded) {
    auto result = rule.evaluate(current, {previous("A", minutes(10) + seconds(1)), previous("B", seconds(1))});
    EXPECT_FALSE(result.triggered);
}

TEST_F(FrequencyRuleTest, CurrentAndFutureExcluded) {
    auto result = rule.evaluate(current, {previous("A", seconds(1)), previous("B", seconds(0)),
                                         previous("C", -seconds(1)), current});
    EXPECT_FALSE(result.triggered);
}

TEST_F(FrequencyRuleTest, OtherUserExcluded) {
    auto result = rule.evaluate(current, {previous("A", seconds(1)), previous("B", seconds(1), "USER-002")});
    EXPECT_FALSE(result.triggered);
}

TEST_F(FrequencyRuleTest, SameTransactionIdExcluded) {
    auto result = rule.evaluate(current, {previous("A", seconds(1)), previous("CURRENT", seconds(1))});
    EXPECT_FALSE(result.triggered);
}

TEST_F(FrequencyRuleTest, InvalidWindow) {
    EXPECT_THROW(FrequencyRule(seconds(0), 2, 15), std::invalid_argument);
    EXPECT_THROW(FrequencyRule(seconds(-1), 2, 15), std::invalid_argument);
}

TEST_F(FrequencyRuleTest, InvalidTransactionCount) {
    EXPECT_THROW(FrequencyRule(minutes(10), 0, 15), std::invalid_argument);
}

TEST_F(FrequencyRuleTest, InvalidRiskPoints) {
    EXPECT_THROW(FrequencyRule(minutes(10), 2, 0), std::invalid_argument);
    EXPECT_THROW(FrequencyRule(minutes(10), 2, 101), std::invalid_argument);
}
