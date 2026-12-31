cmake_minimum_required(VERSION 3.20)
project(wslpm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8 /W3)
endif()
add_compile_definitions(UNICODE _UNICODE)
include_directories(src)

# Win32 GUI application (no console)
add_executable(wslpm WIN32
    src/main.cpp
    src/app.cpp
    src/wsl_bridge.cpp
    src/operations.cpp
    src/theme.cpp
    src/i18n.cpp
    res/app.rc
)

target_link_libraries(wslpm PRIVATE
    user32 gdi32 shell32 dwmapi comctl32 uxtheme crypt32 comdlg32 advapi32 cfgmgr32
)

if(MSVC)
    # app.rc embeds its own manifest; stop the linker from adding a second one.
    # Libraries come from System32 only: the program runs elevated, and a DLL lying
    # next to a downloaded exe must not.
    target_link_options(wslpm PRIVATE /MANIFEST:NO /DEPENDENTLOADFLAG:0x800)
endif()

enable_testing()
add_executable(selftest tests/selftest.cpp src/i18n.cpp src/theme.cpp src/operations.cpp src/wsl_bridge.cpp)
add_executable(opstest tests/opstest.cpp src/operations.cpp src/i18n.cpp)
foreach(test selftest opstest)
    target_link_libraries(${test} PRIVATE user32 gdi32 shell32 dwmapi uxtheme crypt32 advapi32 cfgmgr32)
    add_test(NAME ${test} COMMAND ${test})
endforeach()
