
#include "../include/Comparaison.h"
#include "../include/Grille.h"

// Méthode pour comparer les dimensions de deux grilles
bool Comparaison::memeTaille(const Grille& grille1, const Grille& grille2) const {
    return grille1.getNbLignes() == grille2.getNbLignes()
        && grille1.getNbColonnes() == grille2.getNbColonnes();
}
