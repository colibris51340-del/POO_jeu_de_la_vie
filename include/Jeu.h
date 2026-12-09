#pragma once

#include "Grille.h"
#include "CalculGeneration.h"
#include "Regles.h"

class Jeu {
private:
    // grille du tour actuel
    Grille grille;
    CalculGeneration calculGeneration;

    // je garde une référence vers la règle utilisée par le jeu
    const Regles& regles;

    // compteur des tours déjà calculés
    int nbGenerations;
    // nb max de tours autorisés
    int maxGenerations;

    // vaut vrai quand la grille ne change plus
    bool grilleStable;

public:
    Jeu(
        Grille grilleInitiale,
        const Regles& regles,
        int maxGenerations
    );

    // je fais avancer le jeu d'un tour
    void avancer();

    // je vérifie si la grille est stable ou si on a atteint la limite
    bool estTermine() const;

    // je donne accès à la grille pr l'afficher ou l'enregistrer
    const Grille& getGrille() const;

    // je donne le nb de tours calculés
    int getNbGenerations() const;
};