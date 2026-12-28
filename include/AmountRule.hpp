#pragma once

#include <string>
#include <cstdint>

#include "IFraudRule.hpp"

class AmountRule : public IFraudRule{
    private:
    std::string currency_;
    std::int64_t thresholdMinor_;
    int riskPoints_;
    public:
    AmountRule(std::string currency, std::int64_t thresholdMinor, int riskPoints);

    RuleResult evaluate(const Transaction & transaction, const std::vector <Transaction> & history) const override;

};
