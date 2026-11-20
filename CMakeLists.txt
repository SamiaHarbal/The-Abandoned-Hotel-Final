cmake_minimum_required(VERSION 3.21)
project(TheAbandonedHotel_PartieB3D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Utilise raylib installee si CMake la trouve. Sinon, telechargement automatique.
find_package(raylib QUIET CONFIG)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(raylib)
endif()

add_library(ClassesPOO STATIC
    ClassesPOO/Salle.cpp ClassesPOO/Salle1.cpp ClassesPOO/Salle2.cpp ClassesPOO/Salle3.cpp
    ClassesPOO/Puzzle.cpp ClassesPOO/Question.cpp ClassesPOO/Sablier.cpp ClassesPOO/Bombe.cpp)
target_include_directories(ClassesPOO PUBLIC ClassesPOO)

add_library(PartieB3D STATIC
    PartieB3D/Chambre13Decor.cpp
    PartieB3D/ReceptionDecor.cpp
    PartieB3D/SousSolDecor.cpp
    PartieB3D/ScenePartieB3D.cpp
    PartieB3D/ScenePartieB3D.h)
target_include_directories(PartieB3D PUBLIC PartieB3D)
target_link_libraries(PartieB3D PUBLIC raylib ClassesPOO)

# Cette demonstration possede son propre main() et ne doit PAS etre copiee
# dans le projet principal de votre binome.
add_executable(DemoPartieB3D PartieB3D/DemoPartieB3D.cpp)
target_link_libraries(DemoPartieB3D PRIVATE PartieB3D)
add_executable(TheAbandonedHotel
    "The Abondoned Hotel/main.cpp"
    "The Abondoned Hotel/Jeu.cpp"
    "The Abondoned Hotel/Joueur.cpp"
    "The Abondoned Hotel/Interface.cpp"
    "The Abondoned Hotel/ObjetInteractif.cpp")
target_link_libraries(TheAbandonedHotel PRIVATE PartieB3D)

foreach(target IN ITEMS DemoPartieB3D TheAbandonedHotel)
    add_custom_command(TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/reception/shaders"
        "$<TARGET_FILE_DIR:${target}>/assets/reception/shaders"
        VERBATIM)
endforeach()

if(MSVC)
    target_compile_options(ClassesPOO PRIVATE /W3 /utf-8)
    target_compile_options(PartieB3D PRIVATE /W3 /utf-8)
    target_compile_options(DemoPartieB3D PRIVATE /W3 /utf-8)
    target_compile_options(TheAbandonedHotel PRIVATE /W3 /utf-8)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(TestIntegrationPOO tests/IntegrationPOO.cpp)
    target_link_libraries(TestIntegrationPOO PRIVATE PartieB3D)
    if(MSVC)
        target_compile_options(TestIntegrationPOO PRIVATE /W3 /utf-8)
    endif()
    add_test(NAME IntegrationPOO COMMAND TestIntegrationPOO)
endif()
