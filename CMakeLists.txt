cmake_minimum_required(VERSION 3.20)
project(win_lite_c VERSION 0.4.4 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /O2 /Zi)
else()
    add_compile_options(-Wall -Wextra -Werror -O2 -D_GNU_SOURCE)
endif()

add_library(win_lite_core STATIC
    core/src/wl_theme.c
    core/src/wl_d2d.c
    core/src/wl_win_util.c
    core/src/wl_guardian.c
    core/src/wl_popup_menu.c
)
target_include_directories(win_lite_core PUBLIC core/include)

add_library(quicksearch_core STATIC quicksearch/src/qs_core.c)
target_include_directories(quicksearch_core PUBLIC quicksearch/include core/include)
target_link_libraries(quicksearch_core PUBLIC win_lite_core)

add_library(rust_explorer_core STATIC rust-explorer/src/re_core.c)
target_include_directories(rust_explorer_core PUBLIC rust-explorer/include core/include)
target_link_libraries(rust_explorer_core PUBLIC win_lite_core)

add_library(rust_taskbar_core STATIC rust-taskbar/src/tb_core.c)
target_include_directories(rust_taskbar_core PUBLIC rust-taskbar/include core/include)
target_link_libraries(rust_taskbar_core PUBLIC win_lite_core)

add_library(win_lite_settings_core STATIC win-lite-settings/src/st_core.c)
target_include_directories(win_lite_settings_core PUBLIC win-lite-settings/include core/include)
target_link_libraries(win_lite_settings_core PUBLIC win_lite_core)

add_library(win_lite_installer_core STATIC win-lite-installer/src/inst_core.c)
target_include_directories(win_lite_installer_core PUBLIC win-lite-installer/include core/include)
target_link_libraries(win_lite_installer_core PUBLIC win_lite_core)

if(WIN32)
    set(WIN_LIBS dwmapi user32 gdi32 shell32 advapi32 ole32 oleaut32 psapi)

    add_executable(quicksearch WIN32 quicksearch/src/main_win.c)
    target_link_libraries(quicksearch PRIVATE quicksearch_core ${WIN_LIBS})

    add_executable(rust-explorer WIN32 rust-explorer/src/main_win.c)
    target_link_libraries(rust-explorer PRIVATE rust_explorer_core ${WIN_LIBS})

    add_executable(rust-taskbar WIN32 rust-taskbar/src/main_win.c)
    target_link_libraries(rust-taskbar PRIVATE rust_taskbar_core ${WIN_LIBS})

    add_executable(win-lite-settings WIN32 win-lite-settings/src/main_win.c)
    target_link_libraries(win-lite-settings PRIVATE win_lite_settings_core ${WIN_LIBS})

    add_executable(WinLite-Setup WIN32 win-lite-installer/src/main_win.c)
    target_link_libraries(WinLite-Setup PRIVATE win_lite_installer_core ${WIN_LIBS})
endif()

include(CTest)
enable_testing()
add_executable(win_lite_c_tests tests/test_all.c)
if(MSVC)
    set_target_properties(win_lite_c_tests PROPERTIES LINK_FLAGS "/DEBUG")
endif()
target_link_libraries(win_lite_c_tests PRIVATE
    win_lite_core
    quicksearch_core
    rust_explorer_core
    rust_taskbar_core
    win_lite_settings_core
    win_lite_installer_core
)
if(UNIX AND NOT APPLE)
    target_link_libraries(win_lite_c_tests PRIVATE m)
endif()
add_test(NAME win_lite_c_tests COMMAND win_lite_c_tests)
