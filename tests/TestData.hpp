#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include <utility>

#include "Transaction.hpp"

namespace testdata {
inline const auto fixedTime = std::chrono::system_clock::time_point{}
                            + std::chrono::hours(24);

inline Transaction makeTransaction(
    std::string id = "TX-001",
    std::string userId = "USER-001",
    std::int64_t amount = 10000,
    std::string currency = "RUB",
    std::chrono::system_clock::time_point timestamp = fixedTime
) {
    return Transaction(std::move(id), std::move(userId), amount,
                       std::move(currency), "M-001", "RU", timestamp);
}
}
