cmake_minimum_required(VERSION 3.15)
project(LMS-Recommender-CPP VERSION 1.0.0 LANGUAGES CXX)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find required packages
find_package(Armadillo REQUIRED)

# mlpack 4.x is header-only. Try CMake config first, then fall back to manual detection.
find_package(mlpack QUIET CONFIG)
if(NOT mlpack_FOUND)
    # Fallback: look for mlpack header directly
    find_path(MLPACK_INCLUDE_DIR mlpack/core.hpp
        HINTS
            ${CMAKE_PREFIX_PATH}
            ENV MSYSTEM_PREFIX
        PATH_SUFFIXES include
    )
    if(MLPACK_INCLUDE_DIR)
        message(STATUS "Found mlpack headers: ${MLPACK_INCLUDE_DIR}")
        # Create an imported interface target for mlpack (header-only)
        add_library(mlpack::mlpack INTERFACE IMPORTED)
        set_target_properties(mlpack::mlpack PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${MLPACK_INCLUDE_DIR}"
        )
        # Find stb headers (used by mlpack for image loading)
        find_path(STB_INCLUDE_DIR stb/stb_image.h stb_image.h
            HINTS ${MLPACK_INCLUDE_DIR} ${CMAKE_PREFIX_PATH}
            PATH_SUFFIXES include include/stb
        )
        if(STB_INCLUDE_DIR)
            set_property(TARGET mlpack::mlpack APPEND PROPERTY
                INTERFACE_INCLUDE_DIRECTORIES "${STB_INCLUDE_DIR}")
        endif()
    else()
        message(FATAL_ERROR "Could not find mlpack headers. Install mlpack or set CMAKE_PREFIX_PATH.")
    endif()
endif()

# Create directories for data and models if they don't exist
file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/data)
file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/models)

# Source files
set(LMS_SOURCES
    src/lms/Book.cpp
    src/lms/User.cpp
    src/lms/Transaction.cpp
    src/lms/LMSService.cpp
)

set(RECOMMENDER_SOURCES
    src/recommender/DatasetBuilder.cpp
    src/recommender/Trainer.cpp
    src/recommender/Recommender.cpp
)

# Main executable
add_executable(lms_recommender
    src/main.cpp
    ${LMS_SOURCES}
    ${RECOMMENDER_SOURCES}
)

# Include directories
target_include_directories(lms_recommender PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${ARMADILLO_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(lms_recommender PRIVATE
    ${ARMADILLO_LIBRARIES}
    mlpack::mlpack
)

# Set output directory
set_target_properties(lms_recommender PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Platform-specific settings
if(WIN32)
    # Windows-specific settings
    target_compile_definitions(lms_recommender PRIVATE _CRT_SECURE_NO_WARNINGS _USE_MATH_DEFINES)
endif()

# Print configuration info
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Armadillo found: ${ARMADILLO_FOUND}")
