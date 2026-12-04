cmake_minimum_required(VERSION 3.16)
project(Statki CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Zabezpieczenie dla CMake 4.x przy pobieraniu SFML 2.6.2
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Budowanie SFML statycznie, aby plik .exe dzialal bez zewnetrznych .dll
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SFML)

add_executable(Statki
        src/main.cpp
        src/Plansza.cpp
        src/Gracz.cpp
        src/Gra.cpp
        include/Czcionka.h
        include/Gra.h
        include/Gracz.h
        include/Plansza.h
        include/Statek.h
        include/Typy.h
)

target_include_directories(Statki PRIVATE include)

target_link_libraries(Statki PRIVATE sfml-graphics)

if (MINGW)
    target_link_options(Statki PRIVATE
            -static-libgcc
            -static-libstdc++
            -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
    )
endif()