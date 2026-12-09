#pragma once

#include "Regles.h"

// les règles classiques du jeu de la vie
class ReglesConway : public Regles {
public:
    // j'utilise les règles de conway pr décider du prochain état
    bool calculerEtat(
        bool vivante,
        int nbVoisinsVivants
    ) const override;
};