
cmake_minimum_required(VERSION 3.16)

project(Projet_POO LANGUAGES CXX)

# Configuration du langage
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Sources du projet
add_executable(Projet_POO

    # Programme principal
    "src/main.cpp"

    # Gestion du lancement
    "include/Lancement.h"
    "src/Lancement.cpp"

    # Gestion des cellules
    "include/Cellule.h"
    "src/Cellule.cpp"
    "include/EstVivante.h"
    "src/EstVivante.cpp"
    "include/EstMorte.h"
    "src/EstMorte.cpp"

    # Gestion de la grille
    "include/Grille.h"
    "src/Grille.cpp"
    "include/GrilleInitiale.h"
    "src/GrilleInitiale.cpp"
    "include/EnregistrementGrille.h"
    "src/EnregistrementGrille.cpp"
    "include/Comparaison.h"
    "src/Comparaison.cpp"

    # Gestion du jeu
    "include/Jeu.h"
    "src/Jeu.cpp"
    "include/CalculGeneration.h"
    "src/CalculGeneration.cpp"
    "include/Voisinage.h"
    "src/Voisinage.cpp"

    # Règles
    "include/ReglesConway.h"
    "src/ReglesConway.cpp"

    # Affichage
    "include/AffichageGrille.h"
    "src/AffichageGrille.cpp"
    "include/SFML.h"
    "src/SFML.cpp"
)

# Répertoire des fichiers d'en-tête
target_include_directories(Projet_POO PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Emplacement de SFML 3.1
set(SFML_DIR
    "C:/Users/Utilisateur/Libraries/SFML/SFML-3.1.0/lib/cmake/SFML"
    CACHE PATH "Emplacement de SFML"
)

# Recherche de SFML
find_package(SFML 3.1 CONFIG REQUIRED
    COMPONENTS Graphics Window System
)

# Liaison des bibliothèques
target_link_libraries(Projet_POO PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Activation des tests
include(CTest)

if(BUILD_TESTING)

    # Exécutable dédié aux tests unitaires
    add_executable(TestsJeu
        tests/TestsJeu.cpp

        src/Cellule.cpp
        src/EstVivante.cpp
        src/EstMorte.cpp
        src/Grille.cpp
        src/CalculGeneration.cpp
        src/Voisinage.cpp
        src/Jeu.cpp
        src/ReglesConway.cpp
    )

    target_include_directories(TestsJeu PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    # Enregistrement du test auprès de CTest
    add_test(
        NAME TestsJeu
        COMMAND TestsJeu
    )

endif()