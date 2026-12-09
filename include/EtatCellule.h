#pragma once

// classe de base pr les deux états possibles
class EtatCellule {
public:
    // chaque état indique si la cellule est vivante
    virtual bool getEtat() const = 0;

    // permet de détruire l'état via un pointeur vers la classe de base
    virtual ~EtatCellule() = default;
};