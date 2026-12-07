#include "Grille.h"

#include <stdexcept>
#include <utility>

namespace LogiqueMetier {

Grille::Grille(int nbLignes, int nbColonnes,
               std::unique_ptr<PositionGrille::Positionnement> positionnement)
    : positionnement(std::move(positionnement)) {
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw std::invalid_argument("La grille doit avoir au moins une ligne et une colonne");
    }

    if (this->positionnement == nullptr) {
        throw std::invalid_argument("Il faut un positionnement pour la grille");
    }

    if (static_cast<std::size_t>(nbLignes) > cellules.max_size() / nbColonnes) {
        throw std::length_error("La grille est trop grande");
    }

    this->nbLignes = nbLignes;
    this->nbColonnes = nbColonnes;
    cellules.resize(static_cast<std::size_t>(nbLignes) * nbColonnes);
}

int Grille::getNbLignes() const {
    return nbLignes;
}

int Grille::getNbColonnes() const {
    return nbColonnes;
}

std::size_t Grille::indice(int ligne, int colonne) const {
    if (ligne < 0 || ligne >= nbLignes || colonne < 0 || colonne >= nbColonnes) {
        throw std::out_of_range("La cellule est en dehors de la grille");
    }

    // je retrouve la cellule dans le tableau avec sa ligne et sa colonne
    return static_cast<std::size_t>(ligne) * nbColonnes + colonne;
}

Cellule& Grille::cellule(int ligne, int colonne) {
    return cellules[indice(ligne, colonne)];
}

const Cellule& Grille::cellule(int ligne, int colonne) const {
    return cellules[indice(ligne, colonne)];
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    indice(ligne, colonne);

    // je laisse le positionnement gérer les bords de la grille
    std::vector<PositionGrille::Position> voisines =
        positionnement->voisines(ligne, colonne, nbLignes, nbColonnes);

    int nbVivantes = 0;

    for (std::size_t i = 0; i < voisines.size(); i++) {
        if (cellule(voisines[i].ligne, voisines[i].colonne).estVivante()) {
            nbVivantes++;
        }
    }

    return nbVivantes;
}

void Grille::appliquerEtats(const std::vector<std::uint8_t>& etats) {
    if (etats.size() != cellules.size()) {
        throw std::invalid_argument("Il faut un etat par cellule");
    }

    // je vérifie tous les états avant de commencer à modifier la grille
    for (std::size_t i = 0; i < etats.size(); i++) {
        if (etats[i] > 1) {
            throw std::invalid_argument("Un etat doit valoir 0 ou 1");
        }
    }

    for (std::size_t i = 0; i < cellules.size(); i++) {
        // je garde les obstacles dans leur état actuel
        if (!cellules[i].estObstacle()) {
            cellules[i].changerEtat(etats[i] == 1);
        }
    }
}

bool Grille::estIdentique(const Grille& autre) const {
    if (nbLignes != autre.nbLignes || nbColonnes != autre.nbColonnes) {
        return false;
    }

    for (std::size_t i = 0; i < cellules.size(); i++) {
        if (cellules[i].estVivante() != autre.cellules[i].estVivante()) {
            return false;
        }

        if (cellules[i].estObstacle() != autre.cellules[i].estObstacle()) {
            return false;
        }
    }

    return true;
}

}
