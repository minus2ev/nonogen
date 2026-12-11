cmake_minimum_required(VERSION 3.15)

project(nonogen VERSION 0.1 LANGUAGES CXX)

include(CTest)

SET(HEADERS
    src/common.h
    src/image_processor.h
    src/line_solver.h
    src/puzzle_solver.h
    src/puzzle_generator.h
)

SET(SOURCES
    src/image_processor.cpp
    src/line_solver.cpp
    src/puzzle_solver.cpp
    src/puzzle_generator.cpp
)

find_package(Qt6 REQUIRED COMPONENTS Gui Widgets)

add_library(${PROJECT_NAME}-lib STATIC ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME}-lib PRIVATE Qt6::Gui)
target_compile_features(${PROJECT_NAME}-lib PUBLIC cxx_std_17)

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}-lib Qt6::Widgets)

if(BUILD_TESTING)
    target_compile_definitions(nonogen-lib PUBLIC NONOGEN_TESTING)
    add_subdirectory(test)
endif()
