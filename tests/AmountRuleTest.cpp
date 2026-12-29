#include <gtest/gtest.h>
#include <stdexcept>

#include "AmountRule.hpp"
#include "TestData.hpp"

class AmountRuleTest : public ::testing::Test {
protected:
    AmountRule rule{"RUB", 15000, 20};
};

TEST_F(AmountRuleTest, BelowThreshold) {
    auto result = rule.evaluate(testdata::makeTransaction("TX-001", "USER-001", 14999), {});
    EXPECT_EQ(result.ruleName, "AmountRule");
    EXPECT_FALSE(result.triggered);
    EXPECT_EQ(result.riskPoints, 0);
    EXPECT_TRUE(result.reason.empty());
}

TEST_F(AmountRuleTest, ExactlyAtThreshold) {
    auto result = rule.evaluate(testdata::makeTransaction("TX-001", "USER-001", 15000), {});
    EXPECT_TRUE(result.triggered);
    EXPECT_EQ(result.riskPoints, 20);
    EXPECT_FALSE(result.reason.empty());
}

TEST_F(AmountRuleTest, AboveThreshold) {
    auto result = rule.evaluate(testdata::makeTransaction("TX-001", "USER-001", 20000), {});
    EXPECT_TRUE(result.triggered);
    EXPECT_EQ(result.riskPoints, 20);
}

TEST_F(AmountRuleTest, OtherCurrency) {
    auto result = rule.evaluate(testdata::makeTransaction("TX-001", "USER-001", 20000, "USD"), {});
    EXPECT_FALSE(result.triggered);
    EXPECT_EQ(result.riskPoints, 0);
}

TEST_F(AmountRuleTest, InvalidCurrency) {
    EXPECT_THROW(AmountRule("RU", 15000, 20), std::invalid_argument);
}

TEST_F(AmountRuleTest, InvalidThreshold) {
    EXPECT_THROW(AmountRule("RUB", 0, 20), std::invalid_argument);
    EXPECT_THROW(AmountRule("RUB", -100, 20), std::invalid_argument);
}

TEST_F(AmountRuleTest, InvalidRiskPoints) {
    EXPECT_THROW(AmountRule("RUB", 15000, 0), std::invalid_argument);
    EXPECT_THROW(AmountRule("RUB", 15000, 101), std::invalid_argument);
}
