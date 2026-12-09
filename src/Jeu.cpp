#include "../include/Jeu.h"

#include <utility>
#include <stdexcept>
#include <iostream>

// je démarre avc la grille initiale et zéro génération calculée
Jeu::Jeu(
    Grille grilleInitiale,
    const Regles& regles,
    int maxGenerations
)
    // je transfère la grille pr éviter de copier les cellules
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
    // si le jeu est fini je ne calcule plus de génération
    if (estTermine()) return;

    // je calcule le prochain tour avc la grille actuelle
    Grille grilleSuivante =
        calculGeneration.calculerGenerationSuivante(grille, regles);

    // je suppose que tt est pareil jusqu'à trouver une cellule différente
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

        // une seule différence suffit donc je quitte aussi la boucle des lignes
        if (!stable) break;
    }

    // je garde le résultat de la comparaison pr l'afficher
    grilleStable = stable;

    // je mets plus 1 pr afficher le tour qu'on vient de calculer
    std::cout << "Generation " << nbGenerations + 1
        << " : grille stable = "
        << (grilleStable ? "oui" : "non")
        << std::endl;

    // la nouvelle grille devient celle du tour actuel
    grille = std::move(grilleSuivante);
    nbGenerations++;
}



// je vérifie si le jeu doit s'arrêter
bool Jeu::estTermine() const {

    // j'arrête si aucune cellule n'a changé
    if (grilleStable) {
        return true;
    }

    // j'arrête aussi quand le nb max est atteint
    if (nbGenerations >= maxGenerations) {
        return true;
    }

    return false;
}


// je renvoie la grille actuelle sans la copier
const Grille& Jeu::getGrille() const {
    return grille;
}


// je renvoie le nb de générations déjà calculées
int Jeu::getNbGenerations() const {
    return nbGenerations;
}
