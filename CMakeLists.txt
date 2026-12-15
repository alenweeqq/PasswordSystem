cmake_minimum_required(VERSION 3.16)

project(PasswordSystem)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(PasswordCore
    PasswordSettings.cpp
    PasswordGenerator.cpp
    PasswordAnalyzer.cpp
    StrengthCriterion.cpp
    PasswordEvaluator.cpp
    RecommendationGenerator.cpp
)

add_executable(password_system
    main.cpp
    Application.cpp
)

target_link_libraries(password_system PRIVATE PasswordCore)

add_subdirectory(
    ../googletest-main
    ${CMAKE_BINARY_DIR}/googletest
)

add_executable(password_tests PasswordTests.cpp)

target_link_libraries(password_tests PRIVATE PasswordCore GTest::gtest)

file(COPY resources DESTINATION ${CMAKE_BINARY_DIR})

enable_testing()

add_test(NAME PasswordTests COMMAND password_tests)