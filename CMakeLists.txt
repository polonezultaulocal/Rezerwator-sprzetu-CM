cmake_minimum_required(VERSION 3.20)
project(rezerwator VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Wersja wyświetlana przez `rezerwator --wersja` (pipeline wydania podaje ją z tagu).
set(REZERWATOR_WERSJA "${PROJECT_VERSION}" CACHE STRING "Wersja programu")

add_library(rezerwator_lib
    src/czas.cpp
    src/przedzial_czasu.cpp
    src/zasob.cpp
    src/sprzet.cpp
    src/rezerwacja.cpp
    src/menedzer_rezerwacji.cpp)
target_include_directories(rezerwator_lib PUBLIC include)
if(MSVC)
    target_compile_options(rezerwator_lib PUBLIC /W4)
else()
    target_compile_options(rezerwator_lib PUBLIC -Wall -Wextra -Wpedantic)
endif()

add_executable(rezerwator src/main.cpp)
target_link_libraries(rezerwator PRIVATE rezerwator_lib)
target_compile_definitions(rezerwator PRIVATE REZERWATOR_WERSJA="${REZERWATOR_WERSJA}")

# ---------- Testy (GoogleTest) ----------
option(REZERWATOR_BUILD_TESTS "Buduj testy jednostkowe" ON)
if(REZERWATOR_BUILD_TESTS)
    enable_testing()
    # Najpierw GoogleTest zainstalowany w systemie, a gdy go brak, pobieramy go.
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(testy
        tests/test_czas.cpp
        tests/test_przedzial_czasu.cpp
        tests/test_zasoby.cpp
        tests/test_rezerwacja.cpp
        tests/test_menedzer.cpp)
    target_link_libraries(testy PRIVATE rezerwator_lib GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(testy)
endif()
