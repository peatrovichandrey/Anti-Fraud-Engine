#pragma once

#include <string>

struct RuleResult {
    std::string ruleName;
    bool triggered;
    int riskPoints;
    std::string reason;
};