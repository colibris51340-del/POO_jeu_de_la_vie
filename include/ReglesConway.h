#pragma once

#include "Regles.h"

// Cette classe applique les règles du jeu de la vie de Conway
class ReglesConway : public Regles {
public:
    // Redéfinition de la méthode de la classe Regles
    bool calculerEtat(
        bool vivante,
        int nbVoisinsVivants
    ) const override;
};