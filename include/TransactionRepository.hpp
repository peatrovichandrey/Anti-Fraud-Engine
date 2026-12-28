#pragma once

#include <unordered_map>
#include <vector>
#include <optional>
#include <string>
#include <cstddef>
#include <chrono>

#include "Transaction.hpp"

class TransactionRepository {
private:
    std::unordered_map<std::string, Transaction> transactions_;
    std::unordered_map<std::string, std::vector<std::string>> userIndex_;

public:
    bool add(const Transaction& transaction);

    std::optional<Transaction> findById(const std::string& id) const;

    bool contains(const std::string& id) const;

    std::vector<Transaction> getByUserId(const std::string& userId) const;

    std::vector<Transaction> getByUserIdBetween(
        const std::string& userId,
        std::chrono::system_clock::time_point from,
        std::chrono::system_clock::time_point to
    ) const;

    std::size_t size() const;
};
