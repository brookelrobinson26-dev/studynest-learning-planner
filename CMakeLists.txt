cmake_minimum_required(VERSION 3.16)
project(StudyNest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(studynest_core
    src/Task.cpp src/LessonTask.cpp src/ProjectTask.cpp
    src/Planner.cpp src/PlannerError.cpp)
target_include_directories(studynest_core PUBLIC include)

add_executable(studynest src/main.cpp)
target_link_libraries(studynest PRIVATE studynest_core)

add_executable(studynest_tests tests/test_planner.cpp)
target_link_libraries(studynest_tests PRIVATE studynest_core)

enable_testing()
add_test(NAME StudyNestTests COMMAND studynest_tests)
