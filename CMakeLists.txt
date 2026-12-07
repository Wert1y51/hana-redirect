cmake_minimum_required(VERSION 3.20)
project(HanaRedirect LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Принудительно включаем библиотеку Winsock до всего остального
add_compile_definitions(WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)

include(FetchContent)
FetchContent_Declare(minhook
  GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
  GIT_TAG        v1.3.3)
FetchContent_MakeAvailable(minhook)

FetchContent_Declare(json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.3)
FetchContent_MakeAvailable(json)

add_library(HanaRedirect SHARED
  src/dllmain.cpp
  src/config.cpp
  src/log.cpp
  src/winhttp_hooks.cpp
  src/wininet_hooks.cpp
  src/winsock_hooks.cpp
  src/cert_hooks.cpp)

target_include_directories(HanaRedirect PRIVATE
  ${minhook_SOURCE_DIR}/include
  ${json_SOURCE_DIR}/include
  src)

target_link_libraries(HanaRedirect PRIVATE
  minhook winhttp wininet ws2_32 crypt32 bcrypt version)

add_subdirectory(proxy_version)
add_subdirectory(proxy_winhttp)
target_link_libraries(version_proxy PRIVATE minhook)
target_link_libraries(winhttp_proxy PRIVATE minhook)
