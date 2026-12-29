#include "FrequencyRule.hpp"

#include <stdexcept>    

FrequencyRule::FrequencyRule(std::chrono::seconds window, std::size_t minPreviousCount, int riskPoints) : 
window_(window), minPreviousCount_(minPreviousCount), riskPoints_(riskPoints) {

    if (window_.count() <= 0) {
        throw std::invalid_argument("Invalid time window");
    }

    if (minPreviousCount_ == 0) {
        throw std::invalid_argument("Invalid transaction count");
    }

    if (riskPoints_ <= 0 || riskPoints_ > 100) {
        throw std::invalid_argument("Invalid risk points");
    }
}


RuleResult FrequencyRule::evaluate(const Transaction & transaction, const std::vector <Transaction> & history) const {
    auto currentTime = transaction.getTimestamp();
    auto startTime = currentTime - window_;
    std::size_t count = 0;

    for (const auto& previous : history) {
        if (previous.getUserId() == transaction.getUserId()
            && previous.getId() != transaction.getId()
            && previous.getTimestamp() >= startTime
            && previous.getTimestamp() < currentTime) {

            ++count;
        }
    }

    if (count >= minPreviousCount_) {
        return {
            "FrequencyRule",
            true,
            riskPoints_,
            "Configured frequency rule matched"
        };
    }

    return {
        "FrequencyRule",
        false,
        0,
        ""
    };
}
