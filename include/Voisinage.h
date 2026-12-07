#pragma once

class Grille;

class Positionnement {
    public:
        // Vérifie si une position existe dans la grille
        bool dansGrille(const Grille& grille, int y, int x) const;

        // Compte le nombre de voisins vivants autour d'une cellule
        int compterVoisinsVivants(
            const Grille& grille,
            int y,
            int x
        ) const;
};
