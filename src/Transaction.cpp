#include "Transaction.hpp"

#include <utility>
#include <stdexcept>

Transaction::Transaction(
    std::string id,
    std::string userId,
    std::int64_t amountMinor,
    std::string currency,
    std::string merchantId,
    std::string country,
    std::chrono::system_clock::time_point timestamp
)
    : id_(std::move(id)),
      userId_(std::move(userId)),
      amountMinor_(amountMinor),
      currency_(std::move(currency)),
      merchantId_(std::move(merchantId)),
      country_(std::move(country)),
      timestamp_(timestamp)
{
    if (id_.empty()) {
        throw std::invalid_argument("Empty transaction ID");
    }

    if (userId_.empty()) {
        throw std::invalid_argument("Empty user ID");
    }

    if (amountMinor_ <= 0) {
        throw std::invalid_argument("Invalid amount");
    }

    if (currency_.size() != 3) {
        throw std::invalid_argument("Invalid currency code");
    }

    if (merchantId_.empty()) {
        throw std::invalid_argument("Empty merchant ID");
    }

    if (country_.size() != 2) {
        throw std::invalid_argument("Invalid country code");
    }
}
const std::string& Transaction::getId() const {
    return id_;
}

const std::string& Transaction::getUserId() const {
    return userId_;
}

std::int64_t Transaction::getAmountMinor() const {
    return amountMinor_;
}

const std::string& Transaction::getCurrency() const {
    return currency_;
}

const std::string& Transaction::getMerchantId() const {
    return merchantId_;
}

const std::string& Transaction::getCountry() const {
    return country_;
}

std::chrono::system_clock::time_point
Transaction::getTimestamp() const {
    return timestamp_;
}