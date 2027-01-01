cmake_minimum_required(VERSION 3.24)
project(NRage_Input_Next LANGUAGES C CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64)$"
   OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    message(FATAL_ERROR "Luna's Linux SDK requires x86_64 Linux and Clang")
endif()
set(DOWS "$ENV{DOWS}" CACHE PATH "Path to Luna's dows-release SDK")
if(NOT EXISTS "${DOWS}/cmake/dows.cmake")
    message(FATAL_ERROR "Set DOWS to the dows-release SDK directory")
endif()
include("${DOWS}/cmake/dows.cmake")

set(src "${CMAKE_CURRENT_SOURCE_DIR}/../nrage")
add_library(NRage_Input_Next SHARED
    module.cpp
    ${src}/Debug.cpp
    ${src}/DirectInput.cpp
    ${src}/FileAccess.cpp
    ${src}/GBCart.cpp
    ${src}/goombasav/goombasav.c
    ${src}/goombasav/minilzo-2.06/minilzo.c
    ${src}/Interface.cpp
    ${src}/Luna.cpp
    ${src}/NRagePluginV2.cpp
    ${src}/PakIO.cpp
    ${src}/SDLGamepadBackend.cpp
    ${src}/XInputController.cpp
)
target_compile_features(NRage_Input_Next PRIVATE cxx_std_20)
target_compile_definitions(NRage_Input_Next PRIVATE NRAGE_EXPORTS $<$<CONFIG:Debug>:_DEBUG>)
target_include_directories(NRage_Input_Next PRIVATE "${src}" "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(NRage_Input_Next PRIVATE
    dows::dows dows::user32 dows::gdi32 dows::comctl32 dows::ole32
    dows::dinput dows::xinput dows::SDL3 pthread dl m
)
target_link_options(NRage_Input_Next PRIVATE -Wl,--no-undefined)
set(rc_options -DDOWS -DIDC_STATIC=-1)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    list(APPEND rc_options -D_DEBUG)
endif()
dows_target(NRage_Input_Next SYM nrage.sym RC "${src}/NRagePluginV2.rc" RC_OPTIONS ${rc_options})
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/NRage_Input_Next.res" APPEND
    DEPENDS "${src}/configs/Controller1.cpf" "${src}/configs/Shortcuts.sc")
set_property(TARGET NRage_Input_Next APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/nrage.sym")

install(TARGETS NRage_Input_Next LIBRARY DESTINATION .)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/NRage_Input_Next.res" DESTINATION .)
install(FILES ../LICENSE DESTINATION . RENAME LICENSE.txt)
install(FILES ${src}/LICENSE DESTINATION . RENAME GPL-2.0.txt)
install(FILES ../THIRD_PARTY_NOTICES.md DESTINATION .)
install(FILES ${src}/SDL/LICENSE.txt DESTINATION . RENAME SDL3-LICENSE.txt)
