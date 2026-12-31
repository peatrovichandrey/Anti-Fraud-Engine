cmake_minimum_required(VERSION 3.16)

project(AntiFraudEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(antifraud_core STATIC
    src/Transaction.cpp
    src/UserProfile.cpp
    src/FraudDecision.cpp
    src/TransactionRepository.cpp
    src/AmountRule.cpp
    src/RuleEngine.cpp
    src/FrequencyRule.cpp
    src/RiskScorer.cpp
    src/FraudEngine.cpp
    src/Logger.cpp
)
target_include_directories(antifraud_core PUBLIC
    include
)

add_executable(anti_fraud_engine
    src/main.cpp
)

target_link_libraries(anti_fraud_engine PRIVATE
    antifraud_core
)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    add_executable(anti_fraud_tests
        tests/TransactionTest.cpp
        tests/UserProfileTest.cpp
        tests/FraudDecisionTest.cpp
        tests/TransactionRepositoryTest.cpp
        tests/AmountRuleTest.cpp
        tests/FrequencyRuleTest.cpp
        tests/RuleEngineTest.cpp
        tests/RiskScorerTest.cpp
        tests/FraudEngineTest.cpp
        tests/LoggerTest.cpp
    )

    target_link_libraries(anti_fraud_tests PRIVATE
        antifraud_core
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(anti_fraud_tests)
endif()
