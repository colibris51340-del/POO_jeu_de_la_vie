#include "../include/Projet_POO.h"
#include "../include/SFML.h"
#include "../include/ReglesConway.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

int main() {

    try {

        // 1. Import de la grille initiale
        std::string cheminFichier;

        std::cout << "Entrez le chemin du fichier de la grille initiale : ";
        std::getline(std::cin, cheminFichier);


        // 2. Demande du nombre maximal de générations
        int nb_gen;

        std::cout << "Entrez le nombre de generations voulu : ";

        if (!(std::cin >> nb_gen) || nb_gen < 0) {
            throw std::invalid_argument(
                "Nombre de generations invalide"
            );
        }


        // 3. Chargement de la grille initiale
        GrilleInitiale grilleInitiale;

        Grille grille = grilleInitiale.chargerGrille(cheminFichier);

        // Conservation des dimensions initiales
        int nbLignes = grille.getNbLignes();
        int nbColonnes = grille.getNbColonnes();


        // 4. Création des règles de Conway
        ReglesConway regles;


        // 5. Création du jeu
        // std::move permet de transférer la grille
        // car les cellules contiennent des unique_ptr

        Jeu jeu(
            std::move(grille),
            regles,
            nb_gen
        );


        // 6. Calcul des générations
        while (!jeu.estTermine()) {

            jeu.avancer();

        }


        // 7. Récupération de la grille finale
        const Grille& nouvelleGrille = jeu.getGrille();


        // 8. Vérification des dimensions
        if (nouvelleGrille.getNbLignes() != nbLignes ||
            nouvelleGrille.getNbColonnes() != nbColonnes) {

            throw std::runtime_error(
                "La grille finale n'a pas la meme taille que la grille initiale"
            );
        }


        // 9. Enregistrement de la grille finale
        EnregistrementGrille enregistrement;

        bool success = enregistrement.enregistrerGrille(
            nouvelleGrille,
            cheminFichier
        );

        if (!success) {

            throw std::runtime_error(
                "Impossible d'enregistrer la grille"
            );

        }


        // 10. Affichage de la grille avec SFML
        Affichage affichage;

        affichage.afficherGrille(nouvelleGrille);


        // 11. Informations sur la simulation
        std::cout << "Simulation terminee !" << std::endl;

        std::cout << "Nombre de generations calculees : "
            << jeu.getNbGenerations()
            << std::endl;

    }

    catch (const std::exception& e) {

        std::cerr << "Erreur : " << e.what() << std::endl;

        return 1;

    }

    return 0;
}
