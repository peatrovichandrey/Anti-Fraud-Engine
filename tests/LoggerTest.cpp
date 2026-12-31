#include <gtest/gtest.h>
#include <sstream>

#include "Logger.hpp"

TEST(LoggerTest, WritesMessage) {
    std::ostringstream output;
    Logger logger(output, LogLevel::Debug);

    logger.log(LogLevel::Info, "Engine started");

    EXPECT_EQ(output.str(), "[INFO] Engine started\n");
}

TEST(LoggerTest, IgnoresLowLevelMessages) {
    std::ostringstream output;
    Logger logger(output, LogLevel::Warning);

    logger.log(LogLevel::Info, "Test message");

    EXPECT_TRUE(output.str().empty());
}

TEST(LoggerTest, WritesErrorMessage) {
    std::ostringstream output;
    Logger logger(output, LogLevel::Warning);

    logger.log(LogLevel::Error, "Processing failed");

    EXPECT_EQ(output.str(), "[ERROR] Processing failed\n");
}
