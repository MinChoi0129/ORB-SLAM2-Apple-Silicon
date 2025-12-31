cmake_minimum_required(VERSION 3.10)
project(ORB_SLAM2 VERSION 1.0.0 LANGUAGES CXX)

# ============================================================================
# Build Configuration
# ============================================================================

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -w")

# ============================================================================
# External Dependencies
# ============================================================================

# OpenCV 4 - Image processing and computer vision
find_package(OpenCV REQUIRED)
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
include_directories(${OpenCV_INCLUDE_DIRS})

# Pangolin - 3D Visualization
# Prioritize /usr/local installation (manually built without Python bindings)
set(CMAKE_PREFIX_PATH "/usr/local;${CMAKE_PREFIX_PATH}")
find_package(Pangolin REQUIRED)
include_directories(${Pangolin_INCLUDE_DIRS})

# Remove pango_python to avoid Python dependency issues on macOS
list(REMOVE_ITEM Pangolin_LIBRARIES pango_python)

# Eigen3 - Linear algebra library
find_package(Eigen3 REQUIRED)
include_directories(${EIGEN3_INCLUDE_DIR})

# Boost - Filesystem, system, and serialization
find_package(Boost REQUIRED COMPONENTS filesystem system serialization)
include_directories(${Boost_INCLUDE_DIRS})

# GLEW - OpenGL Extension Wrangler (required for macOS)
find_package(GLEW)
if(GLEW_FOUND)
    include_directories(${GLEW_INCLUDE_DIRS})
    set(GLEW_LIBRARIES ${GLEW_LIBRARY})
else()
    # Fallback to Homebrew installation on macOS
    if(APPLE)
        set(GLEW_INCLUDE_DIRS "/opt/homebrew/include")
        set(GLEW_LIBRARIES "/opt/homebrew/lib/libGLEW.dylib")
        include_directories(${GLEW_INCLUDE_DIRS})
        message(STATUS "Using Homebrew GLEW at: ${GLEW_LIBRARIES}")
    endif()
endif()

# ============================================================================
# Third-party Libraries (bundled)
# ============================================================================

# DBoW2 - Bag-of-Words place recognition library
include_directories(
    ${PROJECT_SOURCE_DIR}/Thirdparty/DBoW2
    ${PROJECT_SOURCE_DIR}/Thirdparty/DBoW2/DBoW2
    ${PROJECT_SOURCE_DIR}/Thirdparty/DBoW2/DUtils
)

file(GLOB DBoW2_SRCS
    "${PROJECT_SOURCE_DIR}/Thirdparty/DBoW2/DBoW2/*.cpp"
    "${PROJECT_SOURCE_DIR}/Thirdparty/DBoW2/DUtils/*.cpp"
)

add_library(DBoW2 STATIC ${DBoW2_SRCS})
target_link_libraries(DBoW2 ${OpenCV_LIBS})
set_target_properties(DBoW2 PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# g2o - Graph optimization library (modified for C++17 compatibility)
include_directories(
    ${PROJECT_SOURCE_DIR}/Thirdparty/g2o
    ${PROJECT_SOURCE_DIR}/Thirdparty/g2o/g2o
)

file(GLOB g2o_SRCS
    "${PROJECT_SOURCE_DIR}/Thirdparty/g2o/g2o/core/*.cpp"
    "${PROJECT_SOURCE_DIR}/Thirdparty/g2o/g2o/types/*.cpp"
    "${PROJECT_SOURCE_DIR}/Thirdparty/g2o/g2o/stuff/*.cpp"
)

add_library(g2o STATIC ${g2o_SRCS})
set_target_properties(g2o PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# ============================================================================
# ORB_SLAM2 Core Library
# ============================================================================

include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/include
)

file(GLOB ORB_SLAM2_SRCS "${PROJECT_SOURCE_DIR}/src/*.cc")

add_library(${PROJECT_NAME} SHARED ${ORB_SLAM2_SRCS})

target_link_libraries(${PROJECT_NAME}
    ${OpenCV_LIBS}
    ${Pangolin_LIBRARIES}
    ${Boost_LIBRARIES}
    ${GLEW_LIBRARIES}
    DBoW2
    g2o
)

# ============================================================================
# Example Applications
# ============================================================================

# Vocabulary converter (text to binary format)
add_executable(binary_vocabulary_creator
    ${PROJECT_SOURCE_DIR}/src/examples/binary_vocabulary_creator.cpp
)
target_link_libraries(binary_vocabulary_creator ${PROJECT_NAME})

# Real-time SLAM with webcam
add_executable(slam_webcam
    ${PROJECT_SOURCE_DIR}/src/examples/slam_webcam.cpp
)
target_link_libraries(slam_webcam ${PROJECT_NAME})

# SLAM with video file
add_executable(slam_video
    ${PROJECT_SOURCE_DIR}/src/examples/slam_video.cpp
)
target_link_libraries(slam_video ${PROJECT_NAME})

# Relocalization with webcam (uses saved map)
add_executable(relocalization_webcam
    ${PROJECT_SOURCE_DIR}/src/examples/relocalization_webcam.cpp
)
target_link_libraries(relocalization_webcam ${PROJECT_NAME})

# Relocalization with video file (uses saved map)
add_executable(relocalization_video
    ${PROJECT_SOURCE_DIR}/src/examples/relocalization_video.cpp
)
target_link_libraries(relocalization_video ${PROJECT_NAME})

# ============================================================================
# Platform-specific Settings
# ============================================================================

if(WIN32)
    add_definitions(-D_CRT_SECURE_NO_DEPRECATE)
    add_definitions(-D_CRT_NONSTDC_NO_DEPRECATE)
endif()

# Display build summary
message(STATUS "")
message(STATUS "========================================")
message(STATUS "  ORB-SLAM2 Build Configuration")
message(STATUS "========================================")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "OpenCV: ${OpenCV_VERSION}")
message(STATUS "Pangolin: ${Pangolin_VERSION}")
message(STATUS "Boost: ${Boost_VERSION}")
message(STATUS "Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Processor: ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "========================================")
message(STATUS "")

