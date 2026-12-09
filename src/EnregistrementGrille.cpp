
#include "../include/EnregistrementGrille.h"
#include "../include/Grille.h"

#include <fstream>

bool EnregistrementGrille::enregistrerGrille(
    const Grille& grille,
    const std::string& chemin
) const {

    // Ouverture du fichier en mode ajout
    std::ofstream fichier(chemin, std::ios::app);

    // Vérification de l'ouverture
    if (!fichier.is_open()) {
        return false;
    }

    // Écriture des dimensions de la grille
    fichier << grille.getNbLignes() << " "
        << grille.getNbColonnes() << "\n";

    // Écriture des cellules
    for (int i = 0; i < grille.getNbLignes(); i++) {

        for (int j = 0; j < grille.getNbColonnes(); j++) {

            if (grille.getCellule(i, j)) {
                fichier << '1';
            }
            else {
                fichier << '0';
            }
        }

        fichier << '\n';
    }

    // Fermeture et vérification de l'écriture
    fichier.close();

    return !fichier.fail();
}
