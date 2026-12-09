#pragma once

#include "Grille.h"
#include "Regles.h"
#include "Voisinage.h"

class CalculGeneration {
private:
    // sert à compter les voisines vivantes autour d'une cellule
    Positionnement voisinage;

public:
    // je reçois la grille du tour actuel et les règles à appliquer
    // je renvoie une autre grille avec les états du tour suivant
    Grille calculerGenerationSuivante(
        const Grille& grilleActuelle,
        const Regles& regles
    ) const;
};