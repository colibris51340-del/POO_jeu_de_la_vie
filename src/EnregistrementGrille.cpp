#include "../include/EnregistrementGrille.h"
#include "../include/Grille.h"

#include <fstream>

bool EnregistrementGrille::enregistrerGrille(const Grille& grille, const std::string& chemin) const {
    // Ouverture du fichier en écriture
    std::ofstream fichier(chemin);

    // Vérification de l'ouverture
    if (!fichier.is_open()) {
        return false;
    }

    // Écriture des dimensions
    fichier << grille.getNbLignes() << " "
        << grille.getNbColonnes() << "\n";

    // Écriture des cellules
    for (int i = 0; i < grille.getNbLignes(); i++)
    {
        for (int j = 0; j < grille.getNbColonnes(); j++)
        {
            if (grille.getCellule(i, j))
                fichier << '1';
            else
                fichier << '0';
        }

        fichier << '\n';
    }

    // Vérification de l'écriture
    return fichier.good();
}
