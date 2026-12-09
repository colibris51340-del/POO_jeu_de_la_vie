
#include "../include/Lancement.h"
#include "../include/SFML.h"
#include "../include/ReglesConway.h"
#include "../include/GrilleInitiale.h"
#include "../include/EnregistrementGrille.h"
#include "../include/Jeu.h"
#include "../include/Grille.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

void Lancement::executer() {

    // 1. Récupération du chemin du fichier contenant la grille initiale
    std::string cheminFichier;

    std::cout << "Entrez le chemin du fichier de la grille initiale : ";
    std::getline(std::cin, cheminFichier);

    // Suppression des guillemets éventuellement saisis
    if (!cheminFichier.empty() && cheminFichier.front() == '"') {
        cheminFichier.erase(0, 1);
    }

    if (!cheminFichier.empty() && cheminFichier.back() == '"') {
        cheminFichier.pop_back();
    }

    // Vérification du chemin
    if (cheminFichier.empty()) {
        throw std::invalid_argument("Le chemin du fichier est vide.");
    }


    // 2. Demande du nombre maximal de générations
    int nb_gen = 0;

    std::cout << "Entrez le nombre de generations voulu : ";

    if (!(std::cin >> nb_gen) || nb_gen < 0) {
        throw std::invalid_argument("Nombre de generations invalide.");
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
    // std::move permet de transférer la grille,
    // car les cellules contiennent des unique_ptr.
    Jeu jeu(
        std::move(grille),
        regles,
        nb_gen
    );


    // 6. Affichage des informations initiales
    std::cout << "Nombre de generations demandees : "
        << nb_gen << std::endl;

    std::cout << "Nombre de generations calculees : "
        << jeu.getNbGenerations() << std::endl;


    // 7. Lancement de l'affichage et de l'animation
    // Les générations sont calculées pendant cette animation.
    Affichage affichage;

    affichage.afficherJeu(jeu);


    // 8. Récupération de la grille finale après l'animation
    const Grille& nouvelleGrille = jeu.getGrille();


    // 9. Vérification des dimensions de la grille finale
    if (nouvelleGrille.getNbLignes() != nbLignes ||
        nouvelleGrille.getNbColonnes() != nbColonnes) {

        throw std::runtime_error(
            "La grille finale n'a pas la meme taille que la grille initiale."
        );
    }


    // 10. Enregistrement de la grille finale
    EnregistrementGrille enregistrement;

    bool success = enregistrement.enregistrerGrille(
        nouvelleGrille,
        cheminFichier
    );

    if (!success) {
        throw std::runtime_error(
            "Impossible d'enregistrer la grille."
        );
    }


    // 11. Informations sur la simulation terminée
    std::cout << "Simulation terminee !" << std::endl;

    std::cout << "Nombre de generations calculees : "
        << jeu.getNbGenerations()
        << std::endl;

    std::cout << "Grille finale enregistree dans : "
        << cheminFichier << std::endl;
}
