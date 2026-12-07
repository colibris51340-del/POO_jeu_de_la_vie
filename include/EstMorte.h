#pragma once

#include "EtatCellule.h"

class EstMorte : public EtatCellule {
    public:
        bool getEtat() const override;
};