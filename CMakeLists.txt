cmake_minimum_required(VERSION 3.20)

project(Projet_POO LANGUAGES CXX)

# Configuration du langage
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CONSTRUIRE_APPLICATION "Construire le programme du jeu" ON)
option(AVEC_SFML "Construire le mode graphique avec SFML" ON)

# L'application et les tests partagent les mêmes classes.
add_library(LogiqueJeu STATIC
    src/Cellule.cpp
    src/EstVivante.cpp
    src/EstMorte.cpp
    src/Grille.cpp
    src/GrilleInitiale.cpp
    src/EnregistrementGrille.cpp
    src/Comparaison.cpp
    src/Voisinage.cpp
    src/ReglesConway.cpp
    src/CalculGeneration.cpp
    src/Jeu.cpp
)

target_include_directories(LogiqueJeu PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(CONSTRUIRE_APPLICATION)
    add_executable(Projet_POO src/Projet_POO.cpp)
    target_link_libraries(Projet_POO PRIVATE LogiqueJeu)

    if(AVEC_SFML)
        find_package(SFML 3.1 CONFIG REQUIRED COMPONENTS Graphics Window System)

        target_sources(Projet_POO PRIVATE
            src/AffichageGrille.cpp
            src/SFML.cpp
        )
        target_compile_definitions(Projet_POO PRIVATE AVEC_SFML)
        target_link_libraries(Projet_POO PRIVATE
            SFML::Graphics
            SFML::Window
            SFML::System
        )
    endif()
endif()

include(CTest)

if(BUILD_TESTING)
    add_executable(TestsJeu tests/TestsJeu.cpp)
    target_link_libraries(TestsJeu PRIVATE LogiqueJeu)
    add_test(NAME LogiqueJeu COMMAND TestsJeu)

    if(CONSTRUIRE_APPLICATION)
        add_test(NAME ModeConsole
            COMMAND "${CMAKE_COMMAND}"
                "-DPROGRAMME=$<TARGET_FILE:Projet_POO>"
                "-DDOSSIER=${CMAKE_CURRENT_BINARY_DIR}/test_console"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/VerifierConsole.cmake"
        )
    endif()
endif()
