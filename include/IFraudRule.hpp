#pragma once

#include <vector>

#include "Transaction.hpp"
#include "RuleResult.hpp"

class IFraudRule {
    public:
    virtual RuleResult evaluate(const Transaction & transaction, const std::vector <std::string> & history) const = 0;
    virtual ~RuleResult() =  default;
};