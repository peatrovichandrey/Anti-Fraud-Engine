
#include "RuleEngine.hpp"

#include <utility>
#include <stdexcept>


void RuleEngine::addRule(std::unique_ptr <IFraudRule> rule){
    if(!rule){
        throw std::invalid_argument("Rule cannot be null");
    }

    rules_.push_back(std::move(rule));
}

std::vector <RuleResult> RuleEngine::evaluateAll(const Transaction & transaction, const std::vector<Transaction> &history) const{
    std::vector <RuleResult> result;

    result.reserve(rules_.size());

    for (const auto & rule : rules_){

        result.push_back(rule->evaluate(transaction, history));

    }
    return result;
}
