cmake_minimum_required(VERSION 3.15)

project(nonogen VERSION 0.1 LANGUAGES CXX)

SET(HEADERS
    src/common.h
    src/line_solver.h
    src/puzzle_solver.h
    src/blocking_queue.h
)

SET(SOURCES
    src/line_solver.cpp
    src/puzzle_solver.cpp
)

add_library(${PROJECT_NAME}-lib STATIC ${SOURCES} ${HEADERS})
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}-lib)

target_compile_definitions(${PROJECT_NAME}-lib PUBLIC
    $<$<CONFIG:Debug>:NONOGEN_DEBUG>
)
add_subdirectory(test EXCLUDE_FROM_RELEASE)
set_property(TARGET ${PROJECT_NAME}-lib PROPERTY
    EXCLUDE_FROM_RELEASE $<NOT:$<CONFIG:Debug>>)
