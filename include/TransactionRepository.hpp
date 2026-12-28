#pragma once

#include <unordered_map>
#include <vector>
#include <optional>
#include <string>
#include <cstddef>

#include "Transaction.hpp"

class TransactionRepository {
private:
    std::unordered_map<std::string, Transaction> transactions_;

public:
    bool add(const Transaction& transaction);

    std::optional<Transaction> findById(const std::string& id) const;

    bool contains(const std::string& id) const;

    std::vector<Transaction> getByUserId(const std::string& userId) const;

    std::size_t size() const;
};
