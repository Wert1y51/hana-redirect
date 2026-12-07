cmake_minimum_required(VERSION 3.20)
project(HanaRedirect LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Принудительно отключаем конфликты Winsock
add_compile_definitions(WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)

include(FetchContent)

# Скачиваем MinHook
FetchContent_Declare(
    minhook
    GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
    GIT_TAG        v1.3.3
)
FetchContent_MakeAvailable(minhook)

# Скачиваем JSON
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
)
FetchContent_MakeAvailable(json)

# Главная DLL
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

# Прокси для version.dll
add_library(version_proxy SHARED
  src/dllmain.cpp
  src/config.cpp
  src/log.cpp
  src/winhttp_hooks.cpp
  src/wininet_hooks.cpp
  src/winsock_hooks.cpp
  src/cert_hooks.cpp
  proxy_version/version.def)

set_target_properties(version_proxy PROPERTIES OUTPUT_NAME "version" PREFIX "")
target_include_directories(version_proxy PRIVATE
  ${minhook_SOURCE_DIR}/include
  ${json_SOURCE_DIR}/include
  src)
target_link_libraries(version_proxy PRIVATE
  minhook winhttp wininet ws2_32 crypt32 bcrypt version)

# Прокси для winhttp.dll
add_library(winhttp_proxy SHARED
  src/dllmain.cpp
  src/config.cpp
  src/log.cpp
  src/winhttp_hooks.cpp
  src/wininet_hooks.cpp
  src/winsock_hooks.cpp
  src/cert_hooks.cpp
  proxy_winhttp/winhttp.def)

set_target_properties(winhttp_proxy PROPERTIES OUTPUT_NAME "winhttp" PREFIX "")
target_include_directories(winhttp_proxy PRIVATE
  ${minhook_SOURCE_DIR}/include
  ${json_SOURCE_DIR}/include
  src)
target_link_libraries(winhttp_proxy PRIVATE
  minhook winhttp wininet ws2_32 crypt32 bcrypt version)
