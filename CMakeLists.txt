cmake_minimum_required(VERSION 3.13)
project(dlt_example CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(automotive-dlt REQUIRED)
find_package(spdlog REQUIRED)

add_executable(${PROJECT_NAME} dlt_example.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE Genivi::dlt spdlog::spdlog_header_only)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/../src)

# find_package(PkgConfig)
# pkg_check_modules(DLT REQUIRED IMPORTED_TARGET automotive-dlt)

# target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::DLT)