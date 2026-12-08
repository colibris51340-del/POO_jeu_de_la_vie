#include "../include/Jeu.h"

#include <utility>
#include <stdexcept>
#include <iostream>

// Constructeur
Jeu::Jeu(
    Grille grilleInitiale,
    const Regles& regles,
    int maxGenerations
)
    : grille(std::move(grilleInitiale)),
    regles(regles),
    nbGenerations(0),
    maxGenerations(maxGenerations),
    grilleStable(false)
{
    if (maxGenerations < 0) {
        throw std::invalid_argument(
            "Le nombre de generations doit etre positif ou nul"
        );
    }
}


// Avancement d'une génération
void Jeu::avancer() {


    void Jeu::avancer() {

        // Vérification des conditions d'arrêt
        if (estTermine()) {
            return;
        }

        // Calcul de la génération suivante
        Grille grilleSuivante =
            calculGeneration.calculerGenerationSuivante(
                grille,
                regles
            );

        // On suppose que la grille est stable
        bool stable = true;

        // Comparaison des deux grilles
        for (int ligne = 0; ligne < grille.getNbLignes(); ligne++) {

            for (int colonne = 0;
                colonne < grille.getNbColonnes();
                colonne++) {

                if (grille.getCellule(ligne, colonne)
                    != grilleSuivante.getCellule(ligne, colonne)) {

                    stable = false;
                    break;
                }
            }

            if (!stable) {
                break;
            }
        }

        // Mise à jour de la stabilité
        grilleStable = stable;

        std::cout << "Generation " << nbGenerations + 1
            << " : grille stable = "
            << (grilleStable ? "oui" : "non")
            << std::endl;

        // Remplacement de la grille actuelle
        grille = std::move(grilleSuivante);

        // Incrémentation du nombre de générations
        nbGenerations++;
    }
     

    // Mise à jour de la stabilité
    grilleStable = stable;

    // Remplacement de la grille actuelle
    grille = std::move(grilleSuivante);

    // Incrémentation du nombre de générations
    nbGenerations++;
}


// Vérification des conditions d'arrêt
bool Jeu::estTermine() const {

    // Arrêt si la grille est stable
    if (grilleStable) {
        return true;
    }

    // Arrêt si le nombre maximal de générations est atteint
    if (nbGenerations >= maxGenerations) {
        return true;
    }

    return false;
}


// Retourne la grille actuelle
const Grille& Jeu::getGrille() const {
    return grille;
}


// Retourne le nombre de générations calculées
int Jeu::getNbGenerations() const {
    return nbGenerations;
}
