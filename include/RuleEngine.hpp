#pragma once

#include <memory>
#include <vector>
#include "IFraudRule.hpp"


class RuleEngine{
    private:
    std::vector <std::unique_ptr<IFraudRule> > rules_;

    public:
    void addRule(std::unique_ptr<IFraudRule> rule);

    std::vector <RuleResult> evaluateAll(const Transaction & transaction, const std::vector<Transaction> &history) const;

};
