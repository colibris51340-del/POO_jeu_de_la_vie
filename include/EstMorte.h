#pragma once

#include "EtatCellule.h"

// représente l'état d'une cellule morte
class EstMorte : public EtatCellule {
    public:
        bool getEtat() const override;
};