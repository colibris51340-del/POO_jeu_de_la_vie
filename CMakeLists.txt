cmake_minimum_required(VERSION 3.20)
project(Projet_POO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CONSTRUIRE_APPLICATION "Construire l'application avec SFML" ON)

# L'application et les tests utilisent la même logique du jeu.
add_library(LogiqueJeu STATIC
    src/Cellule.cpp
    src/EstVivante.cpp
    src/EstMorte.cpp
    src/Grille.cpp
    src/Voisinage.cpp
    src/ReglesConway.cpp
    src/CalculGeneration.cpp
    src/Jeu.cpp
)

if(CONSTRUIRE_APPLICATION)
    find_package(SFML 3.1 REQUIRED COMPONENTS Graphics Window System)

    add_executable(Projet_POO
        src/Projet_POO.cpp
        src/GrilleInitiale.cpp
        src/EnregistrementGrille.cpp
        src/AffichageGrille.cpp
    )

    target_link_libraries(Projet_POO PRIVATE
        LogiqueJeu
        SFML::Graphics
        SFML::Window
        SFML::System
    )
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(TestsJeu tests/TestsJeu.cpp)
    target_link_libraries(TestsJeu PRIVATE LogiqueJeu)
    add_test(NAME LogiqueJeu COMMAND TestsJeu)
endif()
