#include "../include/CalculGeneration.h"

// je calcule une génération entière à partir de la grille actuelle
Grille CalculGeneration::calculerGenerationSuivante(
    const Grille& grilleActuelle,
    const Regles& regles
) const {

    // je récupère le nb de lignes et de colonnes
    int nbLignes = grilleActuelle.getNbLignes();
    int nbColonnes = grilleActuelle.getNbColonnes();

    // je garde une autre grille pr ne pas mélanger les deux générations
    Grille grilleSuivante(nbLignes, nbColonnes);

    // je parcours les lignes de la grille
    for (int ligne = 0; ligne < nbLignes; ligne++) {

        // je parcours les colonnes de la ligne
        for (int colonne = 0; colonne < nbColonnes; colonne++) {

            // je lis si la cellule est vivante avant le changement
            bool etatActuel = grilleActuelle.getCellule(
                ligne,
                colonne
            );

            // je compte les voisines vivantes dans la grille actuelle
            int nbVoisinsVivants = voisinage.compterVoisinsVivants(
                grilleActuelle,
                ligne,
                colonne
            );

            // la règle donne l'état de la cellule au prochain tour
            bool prochainEtat = regles.calculerEtat(
                etatActuel,
                nbVoisinsVivants
            );

            // j'écris le résultat dans la grille suivante
            grilleSuivante.setCellule(
                ligne,
                colonne,
                prochainEtat
            );
        }
    }

    // je renvoie la grille quand tt est calculé
    return grilleSuivante;
}