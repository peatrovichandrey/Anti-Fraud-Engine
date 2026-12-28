#pragma once

#include <string>
#include <cstdint>
#include <chrono>

class Transaction{
    private:
    std::string id_;
    std::string userId_;
    std::int64_t amountMinor_;
    std::string currency_;
    std::string merchantId_;
    std::string country_;
    std::chrono::system_clock::time_point timestamp_;
    public:
    Transaction(
        std::string id,
        std::string userId,
        std::int64_t amountMinor,
        std::string currency,
        std::string merchantId,
        std::string country,
        std::chrono::system_clock::time_point timestamp
    );

    const std::string& getId() const;
    const std::string& getUserId() const;
    std::int64_t getAmountMinor() const;
    const std::string& getCurrency() const;
    const std::string& getMerchantId() const;
    const std::string& getCountry() const;

    std::chrono::system_clock::time_point
        getTimestamp() const;
};