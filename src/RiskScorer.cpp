#include "RiskScorer.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

RiskScorer::RiskScorer(int reviewThreshold, int declineThreshold)
    : reviewThreshold_(reviewThreshold),
      declineThreshold_(declineThreshold)
{
    if (reviewThreshold_ <= 0 ||
        declineThreshold_ > 100 ||
        reviewThreshold_ >= declineThreshold_) {
        throw std::invalid_argument("Invalid risk thresholds");
    }
}

FraudDecision RiskScorer::calculate(
    const Transaction& transaction,
    const std::vector<RuleResult>& results
) const {
    if (results.empty()) {
        throw std::invalid_argument("No rule results");
    }

    int riskScore = 0;
    std::vector<std::string> reasons;

    for (const auto& result : results) {
        if (result.riskPoints < 0 || result.riskPoints > 100) {
            throw std::invalid_argument("Invalid risk points");
        }

        if (result.triggered) {
            riskScore = std::min(100, riskScore + result.riskPoints);
            reasons.push_back(result.reason);
        }
    }

    RiskLevel level;
    DecisionStatus status;

    if (riskScore >= declineThreshold_) {
        level = RiskLevel::High;
        status = DecisionStatus::Declined;
    }
    else if (riskScore >= reviewThreshold_) {
        level = RiskLevel::Medium;
        status = DecisionStatus::Review;
    }
    else {
        level = RiskLevel::Low;
        status = DecisionStatus::Approved;
    }

    return FraudDecision(
        transaction.getId(),
        riskScore,
        level,
        status,
        std::move(reasons)
    );
}
