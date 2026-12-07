#include "../include/EnregistrementGrille.h"


// Enregistrement d'une génération
bool enregistrerGrille(const std::string& chemin, const Grille& grille)
{
    std::ofstream fichier(chemin);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible de creer le fichier "
            << chemin << '\n';
        return false;
    }

    for (const auto& ligne : grille) {

        for (bool cellule : ligne) {
            fichier << (cellule ? '1' : '0');
        }

        fichier << '\n';
    }

    return fichier.good();
}