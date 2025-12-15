cmake_minimum_required(VERSION 3.20)
project(ConstructionFirmDB)

set(CMAKE_CXX_STANDARD 17)

add_executable(ConstructionFirmDB
        src/main.cpp
        src/User.cpp
        src/Construction.cpp
        src/ConstructionFirm.cpp
        src/Building.h
)

target_link_options(ConstructionFirmDB PRIVATE
        -Wl,--subsystem,console
        -Wl,--entry,mainCRTStartup
)
