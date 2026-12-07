#pragma once

#include <memory>
#include "EtatCellule.h"

class Cellule {
private:
    std::unique_ptr<EtatCellule> etat;

public:
    Cellule();

    bool getEtat() const;

    void setEtat(bool nouvelEtat);
};