#include "../include/ReglesConway.h"

// Calcul du prochain état d'une cellule
bool ReglesConway::calculerEtat(
    bool vivante,
    int nbVoisinsVivants
) const {
    if (vivante) {
        // Une cellule vivante survit avec 2 ou 3 voisins vivants
        return nbVoisinsVivants == 2 || nbVoisinsVivants == 3;
    }
    else {
        // Une cellule morte devient vivante avec exactement 3 voisins
        return nbVoisinsVivants == 3;
    }
}

