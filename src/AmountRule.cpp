#include "AmountRule.hpp"

#include <utility>
#include <stdexcept>

AmountRule::AmountRule(
    std::string currency,
    std::int64_t thresholdMinor,
    int riskPoints
)
    : currency_(std::move(currency)),
      thresholdMinor_(thresholdMinor),
      riskPoints_(riskPoints)
{
    if (currency_.size() != 3) {
        throw std::invalid_argument("Invalid currency");
    }

    if (thresholdMinor_ <= 0) {
        throw std::invalid_argument("Invalid threshold");
    }

    if (riskPoints_ <= 0 || riskPoints_ > 100) {
        throw std::invalid_argument("Invalid risk points");
    }
}