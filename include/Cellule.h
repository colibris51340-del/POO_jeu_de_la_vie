#pragma once

#include <memory>
#include "EtatCellule.h"

class Cellule {
private:
    // la cellule possède son état et peut le remplacer
    std::unique_ptr<EtatCellule> etat;

public:
    Cellule();

    // renvoie vrai si la cellule est vivante
    bool getEtat() const;

    // nouvel état vaut vrai pr vivante et faux pr morte
    void setEtat(bool nouvelEtat);
};