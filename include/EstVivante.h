#pragma once

#include "EtatCellule.h"

// représente l'état d'une cellule vivante
class EstVivante : public EtatCellule {
    public:
        bool getEtat() const override;
};