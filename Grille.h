#ifndef GRILLE_H
#define GRILLE_H

#include "Cellule.h"
#include "Positionnement.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace LogiqueMetier {

class Grille {
private:
    int nbLignes;
    int nbColonnes;
    // je range les cellules ligne par ligne dans un seul tableau
    std::vector<Cellule> cellules;
    std::unique_ptr<PositionGrille::Positionnement> positionnement;

    std::size_t indice(int ligne, int colonne) const;

public:
    // le positionnement reçu choisit les voisins normaux ou toriques
    Grille(int nbLignes, int nbColonnes,
           std::unique_ptr<PositionGrille::Positionnement> positionnement);

    int getNbLignes() const;
    int getNbColonnes() const;

    Cellule& cellule(int ligne, int colonne);
    const Cellule& cellule(int ligne, int colonne) const;

    int compterVoisinesVivantes(int ligne, int colonne) const;
    void appliquerEtats(const std::vector<std::uint8_t>& etats);
    bool estIdentique(const Grille& autre) const;
};

}

#endif
