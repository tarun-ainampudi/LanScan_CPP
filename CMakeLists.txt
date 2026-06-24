cmake_minimum_required(VERSION 3.10)
project(lanscan)
add_library(win_interface
    src/interfaces/win.cpp
)
add_executable(lanscan
    src/main.cpp
)
target_link_libraries(lanscan
    win_interface
)
target_link_libraries(win_interface 
    PRIVATE
        iphlpapi
        ws2_32
)