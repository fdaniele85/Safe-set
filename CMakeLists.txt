cmake_minimum_required(VERSION 3.9)
project(safe_set)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -fopenmp")
set(CMAKE_CXX_FLAGS_DEBUG "-Wno-ignored-attributes -gdwarf-4")

include(FetchContent)
FetchContent_Declare(
        dferone
        GIT_REPOSITORY https://github.com/fdaniele85/dferone
        GIT_TAG v1.4.0
)
FetchContent_MakeAvailable(dferone)

add_compile_definitions(ELPP_NO_DEFAULT_LOG_FILE IL_STD)

find_package(docopt COMPONENTS CXX REQUIRED)

add_executable(safe_set main.cpp entities/Instance.cpp algorithm/Decoder.cpp algorithm/Parameters.cpp algorithm/BRKGA.cpp algorithm/BRKGA.h entities/Solution.cpp algorithm/ALNS.cpp algorithm/ALNS.h algorithm/destroy/RandomRemove.cpp algorithm/repair/GreedyAddition.cpp algorithm/IncumbentUpdater.cpp algorithm/repair/BestKInsertionFinder.cpp algorithm/repair/LS.cpp algorithm/repair/LS.h algorithm/destroy/BombRemoval.cpp algorithm/destroy/GreedyRemoval.cpp algorithm/destroy/GreedyRemoval.h algorithm/destroy/BestKRemoveFinder.cpp algorithm/grasp/GRASP.cpp)
target_include_directories(safe_set PRIVATE external ${dferone_SOURCE_DIR} ${DOCOPT_INCLUDE_DIRS})


if (CMAKE_BUILD_TYPE STREQUAL "Release")
        add_compile_options(-fopenmp)
        add_compile_definitions(ELPP_DISABLE_DEBUG_LOGS)

                message("qui")

                #find_package(OpenMP)
                #target_link_libraries(safe_set PUBLIC OpenMP::OpenMP_CXX emon dferone docopt)
                target_link_libraries(safe_set PUBLIC -static -static-libgcc -static-libstdc++ emon dferone docopt pthread dl gomp -fopenmp)
                add_compile_definitions(MATING_FULL_SPEED ELPP_THREAD_SAFE)
else()
        target_link_libraries(safe_set PRIVATE emon dferone docopt)
endif()
