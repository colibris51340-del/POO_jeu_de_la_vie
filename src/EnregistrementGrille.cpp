#include "../include/EnregistrementGrille.h"
#include "../include/Grille.h"

#include <fstream>

bool EnregistrementGrille::enregistrerGrille(const Grille& grille, const std::string& chemin) const {
    // Ouverture du fichier de sortie en écriture
    std::ofstream fichier(chemin);

    if (!fichier.is_open()) {
        return false;
    }

    // Écriture des dimensions puis de la grille au format du sujet
    fichier << grille.getNbLignes() << ' ' << grille.getNbColonnes() << '\n';

    for (int i = 0; i < grille.getNbLignes(); i++)
    {
        for (int j = 0; j < grille.getNbColonnes(); j++)
        {
            if (j > 0) {
                fichier << ' ';
            }

            if (grille.getCellule(i, j)) {
                fichier << '1';
            }
            else {
                fichier << '0';
            }
        }

        fichier << '\n';
    }

    // On vérifie aussi que les dernières données ont été écrites à la fermeture.
    fichier.close();
    return fichier.good();
}
