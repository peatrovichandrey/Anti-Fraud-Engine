#pragma once

#include <vector>

#include "Transaction.hpp"
#include "RuleResult.hpp"

class IFraudRule {
    public:
    virtual RuleResult evaluate(const Transaction & transaction, const std::vector <Transaction> & history) const = 0;
    virtual ~IFraudRule() =  default;
};