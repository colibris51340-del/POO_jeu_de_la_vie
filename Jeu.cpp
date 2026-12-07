#include "Jeu.h"
#include <stdexcept>
#include <utility>

namespace LogiqueMetier {

Jeu::Jeu(Grille grilleInitiale, int maxIterations)  // Je garde la grille reçue pour l'utiliser dans le jeu.
    : grille(std::move(grilleInitiale)) {
    if (maxIterations < 0) {
        throw std::invalid_argument("Le nombre maximal d'iterations doit etre positif ou nul.");  // refuse les limites négatives
    }

    nbIteration = 0;
    this->maxIterations = maxIterations;
    grilleStable = false;
}

bool Jeu::avancer() {
    if (estTermine()) {
        return false;
    }

    // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    throw std::logic_error("Le calcul des generations n'est pas encore branche au jeu.");
}

bool Jeu::estTermine() const {
    if (grilleStable) {
        return true;
    }

    if (nbIteration >= maxIterations) {
        return true;
    }

    return false;
}

const Grille& Jeu::obtenirGrille() const {
    return grille;
}

} 
