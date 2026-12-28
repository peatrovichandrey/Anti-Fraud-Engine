#include "TransactionRepository.hpp"

#include <stdexcept>

bool TransactionRepository::add(const Transaction& transaction) {
    auto [it, inserted] = transactions_.try_emplace(
        transaction.getId(), transaction
    );

    if (!inserted) {
        return false;
    }

    try {
        userIndex_[transaction.getUserId()].push_back(transaction.getId());
    }
    catch (...) {
        // Roll back the insertion if the secondary index cannot be updated.
        transactions_.erase(it);

        auto userIt = userIndex_.find(transaction.getUserId());

        if (userIt != userIndex_.end() && userIt->second.empty()) {
            userIndex_.erase(userIt);
        }

        throw;
    }

    return true;
}

std::optional<Transaction>
TransactionRepository::findById(const std::string& id) const {
    auto it = transactions_.find(id);

    if (it == transactions_.end()) {
        return std::nullopt;
    }

    return it->second;
}

bool TransactionRepository::contains(const std::string& id) const {
    return transactions_.contains(id);
}

std::vector<Transaction>
TransactionRepository::getByUserId(const std::string& userId) const {
    auto it = userIndex_.find(userId);

    if (it == userIndex_.end()) {
        return {};
    }

    std::vector<Transaction> result;
    result.reserve(it->second.size());

    for (const auto& transactionId : it->second) {
        result.push_back(transactions_.at(transactionId));
    }

    return result;
}

std::vector<Transaction>
TransactionRepository::getByUserIdBetween(
    const std::string& userId,
    std::chrono::system_clock::time_point from,
    std::chrono::system_clock::time_point to
) const {
    if (from > to) {
        throw std::invalid_argument("Invalid time range");
    }

    auto it = userIndex_.find(userId);

    if (it == userIndex_.end()) {
        return {};
    }

    std::vector<Transaction> result;

    for (const auto& id : it->second) {
        const auto& transaction = transactions_.at(id);
        auto timestamp = transaction.getTimestamp();

        if (timestamp >= from && timestamp < to) {
            result.push_back(transaction);
        }
    }

    return result;
}

std::size_t TransactionRepository::size() const {
    return transactions_.size();
}
