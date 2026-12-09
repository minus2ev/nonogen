cmake_minimum_required(VERSION 3.15)

Include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.15.2
)
FetchContent_MakeAvailable(Catch2)
include(Catch)

add_executable(nonogen-test solver_test.cpp image_processor_test.cpp)
target_link_libraries(nonogen-test PRIVATE Catch2::Catch2WithMain nonogen-lib Qt6::Gui)
catch_discover_tests(nonogen-test)
