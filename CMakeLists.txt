cmake_minimum_required(VERSION 3.16)
project(KheangTraining LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# Standalone training progress library.
# On macOS / iOS this produces KheangTraining.dylib (no "lib" prefix).
add_library(KheangTraining SHARED TrainingProgress.cpp)
target_include_directories(KheangTraining PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(KheangTraining PRIVATE Threads::Threads)
set_target_properties(KheangTraining PROPERTIES OUTPUT_NAME "KheangTraining" PREFIX "")

# The test program is a host program: it cannot run on iOS,
# so it is only built for non-iOS targets.
if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  add_executable(training_test test_training.cpp)
  target_link_libraries(training_test PRIVATE KheangTraining)

  enable_testing()
  add_test(NAME training_progress COMMAND training_test)
endif()
