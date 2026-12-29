#include <gtest/gtest.h>
#include <chrono>
#include <stdexcept>

#include "UserProfile.hpp"

TEST(UserProfileTest, ValidProfile) {
    const auto now = std::chrono::system_clock::time_point{};
    UserProfile user("USER-001", "RU", now);

    EXPECT_EQ(user.getId(), "USER-001");
    EXPECT_EQ(user.getHomeCountry(), "RU");
    EXPECT_EQ(user.getCreatedAt(), now);
}

TEST(UserProfileTest, EmptyId) {
    EXPECT_THROW(UserProfile("", "RU", {}), std::invalid_argument);
}

TEST(UserProfileTest, InvalidCountryCode) {
    EXPECT_THROW(UserProfile("USER-001", "RUS", {}), std::invalid_argument);
}
