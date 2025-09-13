cmake_minimum_required(VERSION 3.20)
project(TruncatedNormalMLE LANGUAGES CXX)

# Set C++ standard to C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # avoid compiler-specific extensions
include(FetchContent)

# Add source files
add_executable(truncnorm_mle
    src/main.cpp
    src/truncated_normal.cpp
    src/gradient_descent.cpp
    src/utils.cpp
)

# Include headers
target_include_directories(truncnorm_mle PRIVATE include/)

# Fetch nlohmann/json automatically
FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3  # Use the version you want
)
FetchContent_MakeAvailable(nlohmann_json)
target_link_libraries(truncnorm_mle PRIVATE nlohmann_json::nlohmann_json)


# boost::math headers
find_package(Boost REQUIRED)
target_include_directories(truncnorm_mle PRIVATE ${Boost_INCLUDE_DIRS})

set_target_properties(truncnorm_mle PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
