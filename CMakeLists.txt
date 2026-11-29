# Copyright(c) 2019 spdlog authors Distributed under the MIT License (http://opensource.org/licenses/MIT)

cmake_minimum_required(VERSION 3.11)
project(spdlog_examples CXX)

find_package(spdlog REQUIRED)

# ---------------------------------------------------------------------------------------
# Example of using pre-compiled library
# ---------------------------------------------------------------------------------------
add_executable(example example.cpp)
target_link_libraries(example PRIVATE ${spdlog_LIBRARIES} spdlog::spdlog_header_only)
target_include_directories(example PRIVATE ${spdlog_INCLUDE_DIRS})
