#include "../include/CalculGeneration.h"

// Calcul de la génération suivante
Grille CalculGeneration::calculerGenerationSuivante(
    const Grille& grilleActuelle,
    const Regles& regles
) const {

    // Récupération des dimensions de la grille actuelle
    int nbLignes = grilleActuelle.getNbLignes();
    int nbColonnes = grilleActuelle.getNbColonnes();

    // Création d'une nouvelle grille de mêmes dimensions
    Grille grilleSuivante(nbLignes, nbColonnes);

    // Parcours de toutes les lignes
    for (int ligne = 0; ligne < nbLignes; ligne++) {

        // Parcours de toutes les colonnes
        for (int colonne = 0; colonne < nbColonnes; colonne++) {

            // Récupération de l'état actuel de la cellule
            bool etatActuel = grilleActuelle.getCellule(
                ligne,
                colonne
            );

            // Comptage des voisins vivants dans la grille actuelle
            int nbVoisinsVivants = voisinage.compterVoisinsVivants(
                grilleActuelle,
                ligne,
                colonne
            );

            // Les règles déterminent le prochain état de la cellule
            bool prochainEtat = regles.calculerEtat(
                etatActuel,
                nbVoisinsVivants
            );

            // Enregistrement du résultat dans la nouvelle grille
            grilleSuivante.setCellule(
                ligne,
                colonne,
                prochainEtat
            );
        }
    }

    // Une fois tous les états calculés, on renvoie la nouvelle grille
    return grilleSuivante;
}