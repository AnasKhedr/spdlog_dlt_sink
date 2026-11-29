cmake_minimum_required(VERSION 3.13)
project(dlt_example CXX)

find_package(automotive-dlt REQUIRED)

add_executable(${PROJECT_NAME} dlt_example.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE Genivi::dlt)


# find_package(PkgConfig)
# pkg_check_modules(DLT REQUIRED IMPORTED_TARGET automotive-dlt)

# target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::DLT)