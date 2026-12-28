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
RuleResult AmountRule::evaluate(
    const Transaction& transaction,
    const std::vector<Transaction>&history
) const {
    if (transaction.getCurrency() == currency_ &&
        transaction.getAmountMinor() >= thresholdMinor_) {
        return {
            "AmountRule",
            true,
            riskPoints_,
            "Configured amount rule matched"
        };
    }

    return {
        "AmountRule",
        false,
        0,
        ""
    };
}