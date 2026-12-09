#include "../include/Cellule.h"
#include "../include/EstVivante.h"
#include "../include/EstMorte.h"

Cellule::Cellule()
    // une cellule commence morte par défaut
    : etat(std::make_unique<EstMorte>())
{
}

bool Cellule::getEtat() const {
    // c'est l'objet état qui dit si la cellule est vivante
    return etat->getEtat();
}

// Méthode pour changer l'état de la cellule
// make_unique : fonction utilitaire pour créer un unique_ptr
void Cellule::setEtat(bool nouvelEtat) {

    // je remplace l'objet état selon la valeur reçue
    if (nouvelEtat == 1) {
        etat = std::make_unique<EstVivante>();
    }
    else {
        etat = std::make_unique<EstMorte>();
    }
}