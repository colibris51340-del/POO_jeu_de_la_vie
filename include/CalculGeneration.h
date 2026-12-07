#pragma once

#include "Grille.h"
#include "Regles.h"
#include "Voisinage.h"

class CalculGeneration {
private:
    Positionnement voisinage;

public:
    // Reçoit la grille actuelle et les règles à utiliser
    // Renvoie une nouvelle grille contenant la génération suivante
    Grille calculerGenerationSuivante(
        const Grille& grilleActuelle,
        const Regles& regles
    ) const;
};