#include <gtest/gtest.h>
#include <stdexcept>

#include "RiskScorer.hpp"
#include "TestData.hpp"

class RiskScorerTest : public ::testing::Test {
protected:
    RiskScorer scorer{30, 70};
    Transaction transaction = testdata::makeTransaction();

    FraudDecision calculate(int points) const {
        return scorer.calculate(transaction, {{"TestRule", true, points, "Test reason"}});
    }
};

TEST_F(RiskScorerTest, NoTriggeredRules) {
    auto result = scorer.calculate(transaction, {{"InactiveRule", false, 0, ""}});
    EXPECT_EQ(result.getRiskScore(), 0);
    EXPECT_EQ(result.getRiskLevel(), RiskLevel::Low);
    EXPECT_EQ(result.getStatus(), DecisionStatus::Approved);
    EXPECT_TRUE(result.getReasons().empty());
}

TEST_F(RiskScorerTest, SumsTriggeredPointsAndReasons) {
    auto result = scorer.calculate(transaction, {
        {"First", true, 20, "First reason"},
        {"Inactive", false, 0, ""},
        {"Second", true, 15, "Second reason"}
    });
    EXPECT_EQ(result.getTransactionId(), transaction.getId());
    EXPECT_EQ(result.getRiskScore(), 35);
    EXPECT_EQ(result.getStatus(), DecisionStatus::Review);
    ASSERT_EQ(result.getReasons().size(), 2u);
    EXPECT_EQ(result.getReasons()[0], "First reason");
    EXPECT_EQ(result.getReasons()[1], "Second reason");
}

TEST_F(RiskScorerTest, BelowReviewThreshold) {
    auto result = calculate(29);
    EXPECT_EQ(result.getRiskLevel(), RiskLevel::Low);
    EXPECT_EQ(result.getStatus(), DecisionStatus::Approved);
}

TEST_F(RiskScorerTest, ReviewThreshold) {
    auto result = calculate(30);
    EXPECT_EQ(result.getRiskLevel(), RiskLevel::Medium);
    EXPECT_EQ(result.getStatus(), DecisionStatus::Review);
}

TEST_F(RiskScorerTest, BelowDeclineThreshold) {
    EXPECT_EQ(calculate(69).getStatus(), DecisionStatus::Review);
}

TEST_F(RiskScorerTest, DeclineThreshold) {
    auto result = calculate(70);
    EXPECT_EQ(result.getRiskLevel(), RiskLevel::High);
    EXPECT_EQ(result.getStatus(), DecisionStatus::Declined);
}

TEST_F(RiskScorerTest, ScoreCappedAt100) {
    auto result = scorer.calculate(transaction, {
        {"First", true, 80, "First"}, {"Second", true, 60, "Second"}
    });
    EXPECT_EQ(result.getRiskScore(), 100);
    EXPECT_EQ(result.getStatus(), DecisionStatus::Declined);
    EXPECT_EQ(result.getReasons().size(), 2u);
}

TEST_F(RiskScorerTest, EmptyResults) {
    EXPECT_THROW(scorer.calculate(transaction, {}), std::invalid_argument);
}

TEST_F(RiskScorerTest, InvalidRiskPoints) {
    EXPECT_THROW(calculate(-1), std::invalid_argument);
    EXPECT_THROW(calculate(101), std::invalid_argument);
}

TEST_F(RiskScorerTest, InvalidThresholds) {
    EXPECT_THROW(RiskScorer(0, 70), std::invalid_argument);
    EXPECT_THROW(RiskScorer(30, 101), std::invalid_argument);
    EXPECT_THROW(RiskScorer(70, 30), std::invalid_argument);
    EXPECT_THROW(RiskScorer(30, 30), std::invalid_argument);
}
