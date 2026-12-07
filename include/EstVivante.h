#pragma once

#include "EtatCellule.h"

class EstVivante : public EtatCellule {
    public:
        bool getEtat() const override;
};