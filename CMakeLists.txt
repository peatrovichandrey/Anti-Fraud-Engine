cmake_minimum_required(VERSION 3.16)

project(AntiFraudEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(anti_fraud_engine
    src/main.cpp
    src/Transaction.cpp
    src/UserProfile.cpp
    src/FraudDecision.cpp
    src/TransactionRepository.cpp
    src/AmountRule.cpp
    src/RuleEngine.cpp
    src/FrequencyRule.cpp
    src/RiskScorer.cpp
    src/FraudEngine.cpp
)
target_include_directories(anti_fraud_engine PRIVATE
    include
)
