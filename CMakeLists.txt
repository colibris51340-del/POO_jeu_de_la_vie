# CMakeList.txt : projet CMake pour Projet_POO, incluez la source et définissez
# la logique spécifique au projet ici.
#


# Définition de l'exécutable
# Ajoutez une source à l'exécutable de ce projet.
add_executable (Projet_POO 
"src/Projet_POO.cpp" 
"include/Projet_POO.h" 
"include/Cellule.h" 
"src/Cellule.cpp"
"src/Grille.cpp"
"include/Grille.h" 
"include/AffichageGrille.h" 
"src/AffichageGrille.cpp" 
"include/GrilleInitiale.h" 
"src/GrilleInitiale.cpp" "include/EnregistrementGrille.h" "src/EnregistrementGrille.cpp" "include/main.h" "src/main.cpp" "src/Jeu.cpp" "include/Jeu.h" "include/CalculGeneration.h" "src/CalculGeneration.cpp" "include/EtatCellule.h" "include/EstVivante.h" "src/EstVivante.cpp" "src/EstMorte.cpp" "include/Voisinage.h""include/Regles.h""include/ReglesConway.h""src/ReglesConway.cpp""src/Voisinage.cpp")

set_target_properties(Projet_POO PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Emplacement du fichier de configuration SFML
set(SFML_DIR
    "C:/Users/Utilisateur/Libraries/SFML/SFML-3.1.0/lib/cmake/SFML"
)

# Recherche de SFML
find_package(SFML 3.1 COMPONENTS Graphics Window System REQUIRED)

# Liaison des bibliothèques SFML
target_link_libraries(Projet_POO PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)