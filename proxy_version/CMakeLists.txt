add_library(version_proxy SHARED
  ${CMAKE_SOURCE_DIR}/src/dllmain.cpp
  ${CMAKE_SOURCE_DIR}/src/config.cpp
  ${CMAKE_SOURCE_DIR}/src/log.cpp
  ${CMAKE_SOURCE_DIR}/src/winhttp_hooks.cpp
  ${CMAKE_SOURCE_DIR}/src/wininet_hooks.cpp
  ${CMAKE_SOURCE_DIR}/src/winsock_hooks.cpp
  ${CMAKE_SOURCE_DIR}/src/cert_hooks.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/version.def)
set_target_properties(version_proxy PROPERTIES OUTPUT_NAME "version" PREFIX "")
target_link_libraries(version_proxy PRIVATE minhook winhttp wininet ws2_32 crypt32 bcrypt version)
target_include_directories(version_proxy PRIVATE ${minhook_SOURCE_DIR}/include ${json_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(version_proxy PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX _WINSOCKAPI_)
