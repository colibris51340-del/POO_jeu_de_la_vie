#include "../include/Grille.h"


// Constructeur de la classe Grille
Grille::Grille(int lignes, int colonnes) {
	nbLignes = lignes;
	nbColonnes = colonnes;

	// Redimensionner le vecteur 2D pour correspondre aux dimensions de la grille
	// Resize : initialise les vecteurs (x et y) selon les dimensions voulues
	// Chaque cellule est initialisée avec l'état par défaut (0)
	cellules.resize(lignes);

	// Chaque ligne est redimensionnée séparément pour éviter les copies
	for (int ligne = 0; ligne < lignes; ligne++) {
		cellules[ligne].resize(colonnes);
	}
}

// Accesseurs pour le nombre de lignes
int Grille::getNbLignes() const {
    return nbLignes;
}

// Accesseurs pour le nombre de colonnes
int Grille::getNbColonnes() const {
    return nbColonnes;
}

// Accesseurs pour une cellule
bool Grille::getCellule(int x, int y) const {
    return cellules[x][y].getEtat();
}

void Grille::setCellule(int x, int y, bool nouvelEtat) {
	cellules[x][y].setEtat(nouvelEtat);
}
