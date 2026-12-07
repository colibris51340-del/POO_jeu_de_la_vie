#include "../include/Positionnement.h"
#include "../include/Grille.h"
#include "../include/Voisinage.h"


// Vérifie si les coordonnées sont dans les limites de la grille
bool Positionnement::dansGrille(const Grille& grille, int y, int x) const {
    return y >= 0 && y < grille.getNbLignes()  &&  x >= 0 && x < grille.getNbColonnes();
}

// Compte les voisins vivants autour d'une cellule
int Positionnement::compterVoisinsVivants(
    const Grille& grille, int y, int x) const {
    int compteur = 0;

    // Parcours des 8 positions autour de la cellule
    for (int dy = -1; dy <= 1; dy++)
    {
        for (int dx = -1; dx <= 1; dx++)
        {
            // On ignore la cellule étudiée
            if (dy == 0 && dx == 0)
                continue;

			// Calcul des coordonnées du voisin
            int voisinY = y + dy;
            int voisinX = x + dx;

            // Vérification des limites de la grille
            if (dansGrille(grille, voisinY, voisinX))
            {
                if (grille.getCellule(voisinY, voisinX))
                {
                    compteur++;
                }
            }
        }
    }

    return compteur;
}
