cmake_minimum_required(VERSION 3.16)
project(OrderBook LANGUAGES CXX)

add_library(engine src/order_book.cpp)
target_include_directories(engine PUBLIC include)
target_compile_features(engine PUBLIC cxx_std_17)

add_executable(order_book src/main.cpp src/csv.cpp)
target_link_libraries(order_book PRIVATE engine)

include(CTest)
if(BUILD_TESTING)
    add_executable(order_book_tests tests/order_book_tests.cpp)
    target_link_libraries(order_book_tests PRIVATE engine)
    add_test(NAME engine COMMAND order_book_tests)
    add_test(NAME example COMMAND order_book "${CMAKE_CURRENT_SOURCE_DIR}/examples/orders.csv")
    set_tests_properties(example PROPERTIES PASS_REGULAR_EXPRESSION "TRADES 4")
endif()
