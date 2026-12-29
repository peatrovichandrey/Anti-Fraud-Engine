#include <gtest/gtest.h>
#include <chrono>
#include <memory>
#include <stdexcept>

#include "RuleEngine.hpp"
#include "AmountRule.hpp"
#include "FrequencyRule.hpp"
#include "TestData.hpp"

TEST(RuleEngineTest, NoRules) {
    RuleEngine engine;
    EXPECT_TRUE(engine.evaluateAll(testdata::makeTransaction(), {}).empty());
}

TEST(RuleEngineTest, NullRuleRejected) {
    RuleEngine engine;
    EXPECT_THROW(engine.addRule(nullptr), std::invalid_argument);
}

TEST(RuleEngineTest, EvaluatesMultipleRules) {
    using namespace std::chrono;
    RuleEngine engine;
    engine.addRule(std::make_unique<AmountRule>("RUB", 15000, 20));
    engine.addRule(std::make_unique<FrequencyRule>(minutes(10), 2, 15));

    auto current = testdata::makeTransaction("CURRENT", "USER-001", 20000);
    std::vector<Transaction> history{
        testdata::makeTransaction("A", "USER-001", 10000, "RUB", testdata::fixedTime - minutes(2)),
        testdata::makeTransaction("B", "USER-001", 10000, "RUB", testdata::fixedTime - minutes(1))
    };
    auto results = engine.evaluateAll(current, history);
    ASSERT_EQ(results.size(), 2u);
    EXPECT_EQ(results[0].ruleName, "AmountRule");
    EXPECT_TRUE(results[0].triggered);
    EXPECT_EQ(results[0].riskPoints, 20);
    EXPECT_EQ(results[1].ruleName, "FrequencyRule");
    EXPECT_TRUE(results[1].triggered);
    EXPECT_EQ(results[1].riskPoints, 15);
}

TEST(RuleEngineTest, IncludesUntriggeredResults) {
    RuleEngine engine;
    engine.addRule(std::make_unique<AmountRule>("RUB", 15000, 20));
    auto results = engine.evaluateAll(testdata::makeTransaction(), {});
    ASSERT_EQ(results.size(), 1u);
    EXPECT_FALSE(results[0].triggered);
    EXPECT_EQ(results[0].riskPoints, 0);
}
