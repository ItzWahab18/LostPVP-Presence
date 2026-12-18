cmake_minimum_required(VERSION 3.22)
project(lostpvp_native CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(discord_partner_sdk REQUIRED CONFIG)

add_library(lostpvp_native SHARED native-lib.cpp)
target_include_directories(lostpvp_native PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(lostpvp_native discord_partner_sdk::discord_partner_sdk log)
