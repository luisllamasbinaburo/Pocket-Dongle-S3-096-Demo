# Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: AGPL-3.0-only
cmake_minimum_required(VERSION 3.20)
project(DongleDemoSimulator LANGUAGES CXX)

add_executable(dongle_demo_sim main.cpp ../../DongleDemo/DemoState.cpp ../../DongleDemo/DemoView.cpp)
target_include_directories(dongle_demo_sim PRIVATE fake ../../DongleDemo)
target_compile_features(dongle_demo_sim PRIVATE cxx_std_17)
if(MSVC)
    target_compile_options(dongle_demo_sim PRIVATE /W4 /wd4244 /wd4267)
    target_compile_definitions(dongle_demo_sim PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(dongle_demo_sim PRIVATE -Wall -Wextra -Wpedantic)
endif()
