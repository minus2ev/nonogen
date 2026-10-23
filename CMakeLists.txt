cmake_minimum_required(VERSION 3.15)

project(nonogen VERSION 0.1 LANGUAGES CXX)

SET(HEADERS
    src/common.h
    src/line_solver.h
    src/puzzle_solver.h
)

SET(SOURCES
    src/line_solver.cpp
    src/puzzle_solver.cpp
)

find_package(Qt6 REQUIRED COMPONENTS Gui Quick)

add_library(${PROJECT_NAME}-lib STATIC ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME}-lib PRIVATE Qt6::Gui)
target_compile_features(${PROJECT_NAME}-lib PUBLIC cxx_std_17)

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}-lib Qt6::Quick)

target_compile_definitions(${PROJECT_NAME}-lib PUBLIC
    $<$<CONFIG:Debug>:NONOGEN_DEBUG>
)
add_subdirectory(test EXCLUDE_FROM_RELEASE)
set_property(TARGET ${PROJECT_NAME}-lib PROPERTY
    EXCLUDE_FROM_RELEASE $<NOT:$<CONFIG:Debug>>)
