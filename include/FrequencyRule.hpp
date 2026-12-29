#pragma once

#include <chrono>
#include <cstddef>

#include "IFraudRule.hpp"


class FrequencyRule : public IFraudRule{
    private:
    std::chrono::seconds window_;
    std::size_t minPreviousCount_;
    int riskPoints_;
    public:
    FrequencyRule(std::chrono::seconds window, std::size_t minPreviousCount, int riskPoints);

    RuleResult evaluate(const Transaction & transaction, const std::vector <Transaction> & history) const override;


};