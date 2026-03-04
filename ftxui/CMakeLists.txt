cmake_minimum_required(VERSION 3.20)
project(Ftxui CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# -- FTXUI -------------------------------------------------------------------
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG        v5.0.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(ftxui)

# -- アプリ本体 ----------------------------------------------------------------
add_executable(Ftxui
    src/main.cpp
    src/app.cpp
)
target_include_directories(Ftxui PRIVATE src)
target_link_libraries(Ftxui PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)
