#include "../include/ReglesConway.h"

// je calcule l'état suivant avec le nb de voisines vivantes
bool ReglesConway::calculerEtat(
    bool vivante,
    int nbVoisinsVivants
) const {
    if (vivante) {
        // elle survit avec 2 ou 3 voisines vivantes
        return nbVoisinsVivants == 2 || nbVoisinsVivants == 3;
    }
    else {
        // elle devient vivante avec exactement 3 voisines vivantes
        return nbVoisinsVivants == 3;
    }
}

