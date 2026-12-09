#include "../include/Jeu.h"

#include <utility>
#include <stdexcept>
#include <iostream>

// Constructeur de la classe Jeu
Jeu::Jeu(
    Grille grilleInitiale,
    const Regles& regles,
    int maxGenerations
)

    // Initialisation des membres de la classe Jeu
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


// Méthode pour avancer d'une génération
void Jeu::avancer() {
    if (estTermine()) return;

	// Calcul de la génération suivante
    Grille grilleSuivante =
        calculGeneration.calculerGenerationSuivante(grille, regles);

    bool stable = true;

	// Vérification si la grille est stable (aucun changement)
    for (int ligne = 0; ligne < grille.getNbLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getNbColonnes(); ++colonne) {

            if (grille.getCellule(ligne, colonne) !=
                grilleSuivante.getCellule(ligne, colonne)) {

                stable = false;
                break;
            }
        }

        if (!stable) break;
    }

    // On met à jour l'état de stabilité avant de l'afficher.
    grilleStable = stable;

    std::cout << "Generation " << nbGenerations + 1
        << " : grille stable = "
        << (grilleStable ? "oui" : "non")
        << std::endl;

    grille = std::move(grilleSuivante);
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
