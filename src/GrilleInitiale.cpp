
#include "../include/GrilleInitiale.h"

#include <fstream>
#include <string>
#include <stdexcept>

Grille GrilleInitiale::chargerGrille(const std::string& chemin)
{
    // Ouverture du fichier
    std::ifstream fichier(chemin);

    int y, x;

    // Vérification de l'ouverture et lecture des dimensions
    if (!fichier.is_open() || !(fichier >> y >> x) || y <= 0 || x <= 0)
    {
        throw std::runtime_error("Impossible de charger la grille");
    }

    // Création de la grille
    Grille grille(y, x);

    // Lecture du reste de la ligne contenant les dimensions
    std::string ligne;
    std::getline(fichier, ligne);

    // Lecture des lignes de la grille
    for (int i = 0; i < y; i++)
    {
        // Vérification de la lecture et du nombre de colonnes
        if (!std::getline(fichier, ligne) || ligne.size() != x)
        {
            throw std::runtime_error("Format de grille invalide");
        }

        for (int j = 0; j < x; j++)
        {
            // Vérification de la cellule
            if (ligne[j] != '0' && ligne[j] != '1')
            {
                throw std::runtime_error("Cellule invalide");
            }

            // Conversion du caractère en bool
            grille.setCellule(i, j, ligne[j] == '1');
        }
    }

    // Vérification qu'il ne reste pas de données après la grille
    while (std::getline(fichier, ligne))
    {
        if (!ligne.empty())
        {
            throw std::runtime_error("Le fichier contient des lignes supplementaires");
        }
    }

    return grille;
}
