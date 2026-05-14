cmake_minimum_required(VERSION 3.14)
project(media_scanner)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# cpp-httplib
FetchContent_Declare(
  httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.14.3
)
FetchContent_MakeAvailable(httplib)

# nlohmann_json
FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

add_executable(media_scanner
    src/main.cpp
    src/MediaScanner.cpp
    src/MediaScanner.h
    src/MediaExtensions.h
)

target_link_libraries(media_scanner
    PRIVATE
    httplib::httplib
    nlohmann_json::nlohmann_json
    pthread
)
