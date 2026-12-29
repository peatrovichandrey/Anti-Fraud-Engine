#include <gtest/gtest.h>
#include <stdexcept>

#include "FraudDecision.hpp"

TEST(FraudDecisionTest, ValidDecision) {
    FraudDecision decision("TX-001", 45, RiskLevel::Medium,
                           DecisionStatus::Review, {"First reason", "Second reason"});

    EXPECT_EQ(decision.getTransactionId(), "TX-001");
    EXPECT_EQ(decision.getRiskScore(), 45);
    EXPECT_EQ(decision.getRiskLevel(), RiskLevel::Medium);
    EXPECT_EQ(decision.getStatus(), DecisionStatus::Review);
    ASSERT_EQ(decision.getReasons().size(), 2u);
    EXPECT_EQ(decision.getReasons()[0], "First reason");
    EXPECT_EQ(decision.getReasons()[1], "Second reason");
}

TEST(FraudDecisionTest, EmptyTransactionId) {
    EXPECT_THROW(FraudDecision("", 0, RiskLevel::Low, DecisionStatus::Approved, {}),
                 std::invalid_argument);
}

TEST(FraudDecisionTest, ScoreBelowZero) {
    EXPECT_THROW(FraudDecision("TX-001", -1, RiskLevel::Low, DecisionStatus::Approved, {}),
                 std::invalid_argument);
}

TEST(FraudDecisionTest, ScoreAboveMaximum) {
    EXPECT_THROW(FraudDecision("TX-001", 101, RiskLevel::High, DecisionStatus::Declined, {}),
                 std::invalid_argument);
}

TEST(FraudDecisionTest, ScoreBoundaries) {
    EXPECT_NO_THROW(FraudDecision("TX-001", 0, RiskLevel::Low, DecisionStatus::Approved, {}));
    EXPECT_NO_THROW(FraudDecision("TX-002", 100, RiskLevel::High, DecisionStatus::Declined, {}));
}
