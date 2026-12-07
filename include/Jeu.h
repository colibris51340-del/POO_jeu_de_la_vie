#pragma once

#include "Grille.h"
#include "CalculGeneration.h"
#include "Regles.h"

class Jeu {
private:
    Grille grille;
    CalculGeneration calculGeneration;

    // Référence vers les règles choisies pour la simulation
    const Regles& regles;

    int nbGenerations;
    int maxGenerations;

    // Indique si la grille ne change plus
    bool grilleStable;

public:
    Jeu(
        Grille grilleInitiale,
        const Regles& regles,
        int maxGenerations
    );

    // Fait avancer le jeu d'une génération
    void avancer();

    // Vérifie si la simulation doit s'arrêter
    bool estTermine() const;

    // Donne accès à la grille pour l'affichage ou l'enregistrement
    const Grille& getGrille() const;

    int getNbGenerations() const;
};