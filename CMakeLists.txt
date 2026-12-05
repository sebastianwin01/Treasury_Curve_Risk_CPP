cmake_minimum_required(VERSION 3.16)
project(TreasuryCurveRisk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(treasury_curve_cli
    src/main.cpp
    src/Bond.cpp
    src/BondPricing.cpp
    include/treasury/CurveTrade.h
    src/CurveTrade.cpp
    src/BondRisk.cpp
)

target_include_directories(treasury_curve_cli PRIVATE include)