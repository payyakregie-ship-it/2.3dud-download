cmake_minimum_required(VERSION 3.21)
project(urclaim_editor_icon_settings VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "GEODE_SDK is not set. Build this project with the Geode build action or Geode CLI.")
endif()

add_subdirectory("$ENV{GEODE_SDK}" "${CMAKE_CURRENT_BINARY_DIR}/geode")

# Fetch the More Icons API headers used by the optional runtime integration.
CPMAddPackage(
    NAME MoreIcons
    GITHUB_REPOSITORY hiimjasmine00/MoreIcons
    GIT_TAG v2.1.3
    DOWNLOAD_ONLY YES
)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE "${MoreIcons_SOURCE_DIR}/include")
setup_geode_mod(${PROJECT_NAME})
