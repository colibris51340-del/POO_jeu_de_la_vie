#pragma once

#include <iostream>
#include <vector>

#include "Cellule.h"

class Grille
{
private:
    int nbLignes;
    int nbColonnes;

	// Déclaration d'un vecteur 2D de vecteurs de cellules
    std::vector<std::vector<Cellule>> cellules;

public:
    Grille(int lignes, int colonnes);

    int getNbLignes() const;
    int getNbColonnes() const;

    bool getCellule(int ligne, int colonne) const;
	void setCellule(int ligne, int colonne, bool nouvelEtat);
};
