#include "TransactionRepository.hpp"

bool TransactionRepository::add(const Transaction& transaction) {
    return transactions_.try_emplace(
        transaction.getId(), transaction
    ).second;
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
    std::vector<Transaction> result;

    for (const auto& [id, transaction] : transactions_) {
        if (transaction.getUserId() == userId) {
            result.push_back(transaction);
        }
    }

    return result;
}

std::size_t TransactionRepository::size() const {
    return transactions_.size();
}
