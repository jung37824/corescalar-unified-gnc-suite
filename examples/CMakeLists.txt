cmake_minimum_required(VERSION 3.16)
project(corescalar_leo_examples C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Point CORESCALAR_LIB_DIR to the extracted Evaluation / Commercial SDK lib/ directory
set(CORESCALAR_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../lib/linux_x86_64" CACHE PATH "Path to libcs_leo_*.so and libcs_oisl.so")

add_executable(quickstart_leo_pro quickstart_leo_c99.c)
target_include_directories(quickstart_leo_pro PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../include")
target_link_directories(quickstart_leo_pro PRIVATE "${CORESCALAR_LIB_DIR}")
target_link_libraries(quickstart_leo_pro PRIVATE cs_leo_pro m)

add_executable(quickstart_leo_lite quickstart_leo_c99.c)
target_compile_definitions(quickstart_leo_lite PRIVATE CS_LEO_BUILD_LITE=1)
target_include_directories(quickstart_leo_lite PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../include")
target_link_directories(quickstart_leo_lite PRIVATE "${CORESCALAR_LIB_DIR}")
target_link_libraries(quickstart_leo_lite PRIVATE cs_leo_lite m)

add_executable(quickstart_oisl quickstart_oisl_c99.c)
target_include_directories(quickstart_oisl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../include")
target_link_directories(quickstart_oisl PRIVATE "${CORESCALAR_LIB_DIR}")
target_link_libraries(quickstart_oisl PRIVATE cs_oisl m)
