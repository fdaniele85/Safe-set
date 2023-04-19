cmake_minimum_required(VERSION 3.9)
project(safe_set)

add_compile_options(-gdwarf-4)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-Wno-ignored-attributes")

include(FetchContent)
FetchContent_Declare(
        dferone
        GIT_REPOSITORY https://github.com/fdaniele85/dferone
        GIT_TAG v1.1.0
)
FetchContent_MakeAvailable(dferone)

add_compile_definitions(ELPP_NO_DEFAULT_LOG_FILE IL_STD)

find_package(docopt COMPONENTS CXX REQUIRED)

add_executable(safe_set main.cpp entities/Instance.cpp algorithm/Decoder.cpp algorithm/Parameters.cpp algorithm/BRKGA.cpp algorithm/BRKGA.h)
target_include_directories(safe_set PRIVATE external ${dferone_SOURCE_DIR} ${DOCOPT_INCLUDE_DIRS})
target_link_libraries(safe_set PRIVATE emon dferone docopt)

if (CMAKE_BUILD_TYPE STREQUAL "Release")
    find_package(OpenMP)
    add_compile_definitions(ELPP_DISABLE_DEBUG_LOGS)

    if(OpenMP_CXX_FOUND)
        target_link_libraries(safe_set PUBLIC OpenMP::OpenMP_CXX)
        add_compile_definitions(MATING_FULL_SPEED ELPP_THREAD_SAFE)
        add_link_options(-fopenmp)
    endif()
endif()
