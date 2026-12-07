#include "../include/GrilleInitiale.h"

#include <fstream>
#include <iostream>
#include <string>   

Grille GrilleInitiale::chargerGrille(const std::string& chemin) {

    std::ifstream fichier(chemin);

    int y, x;

    if (!fichier.is_open() || !(fichier >> y >> x) || y <= 0 || x <= 0) {
        throw std::runtime_error("Impossible de charger la grille");
    }

    Grille grille(y, x);

    std::string ligne;

    for (int i = 0; i < y; i++) {

        if (!(fichier >> ligne) || ligne.size() != x) {
            throw std::runtime_error("Format de grille invalide");
        }

        for (int j = 0; j < x; j++) {

            if (ligne[j] != '0' && ligne[j] != '1') {
                throw std::runtime_error("Cellule invalide");
            }

            grille.setCellule(i, j, ligne[j] == '1');
        }
    }

    return grille;
}