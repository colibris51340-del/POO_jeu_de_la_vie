#include "../include/Jeu.h"

#include <utility>
#include <stdexcept>

// Initialisation du jeu avec sa grille, ses règles et sa limite
Jeu::Jeu(
    Grille grilleInitiale,
    const Regles& regles,
    int maxGenerations
)
    // Transfert de la grille pour éviter de copier les cellules
    : grille(std::move(grilleInitiale)), regles(regles)
{
    if (maxGenerations < 0) {
        throw std::invalid_argument(
            "Le nombre de generations doit etre positif ou nul"
        );
    }

    this->maxGenerations = maxGenerations;

    nbGenerations = 0;
    grilleStable = false;
}

// Avancement d'une génération
void Jeu::avancer() {

    // Si le jeu est terminé, on quitte la méthode
    if (estTermine()) {
        return;
    }

    // Calcul de la nouvelle grille à partir de la grille actuelle
    Grille grilleSuivante = calculGeneration.calculerGenerationSuivante(
        grille,
        regles
    );

    // On suppose d'abord que les deux grilles sont identiques
    grilleStable = true;

    // Comparaison des états des cellules dans les deux grilles
    for (int ligne = 0; ligne < grille.getNbLignes(); ligne++) {

        for (int colonne = 0; colonne < grille.getNbColonnes(); colonne++) {

            if (grille.getCellule(ligne, colonne)
                != grilleSuivante.getCellule(ligne, colonne)) {

                // Une cellule a changé, donc la grille évolue encore
                grilleStable = false;
            }
        }
    }

    // La génération suivante devient la grille actuelle
    grille = std::move(grilleSuivante);

    // Une génération supplémentaire a été calculée
    nbGenerations++;
}

// Vérification des conditions d'arrêt
bool Jeu::estTermine() const {

    // Arrêt si la grille ne change plus
    if (grilleStable == true) {
        return true;
    }

    // Arrêt si le nombre maximal de générations est atteint
    if (nbGenerations >= maxGenerations) {
        return true;
    }

    return false;
}

// Accès à la grille actuelle sans la copier
const Grille& Jeu::getGrille() const {
    return grille;
}

// Nombre de générations déjà calculées
int Jeu::getNbGenerations() const {
    return nbGenerations;
}