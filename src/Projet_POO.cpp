// Projet_POO.cpp : définit le point d'entrée de l'application.

#include "../include/Projet_POO.h"

using std::cout;
using std::endl;
using std::cin;

int main(){
	
    //Import de la grille initiale
    std::string cheminFichier;
    cout << "Entrez le chemin du fichier de la grille initiale : ";
    cin >> cheminFichier;

    //Demande du nombre de génération max
    int nb_gen;
    cout << "Entrez le nombre de génération voulu : ";
    cin >> nb_gen;

	// Création de la grille initiale à partir du fichier
    GrilleInitiale grilleInitiale;
    Grille grille = grilleInitiale.chargerGrille(cheminFichier);


	// Création d'une instance de la classe Jeu
    Jeu jeu(nb_gen, cheminFichier);







    // Création d'une grille son affichage
    Grille grille(5, 8);
    AffichageGrille affichage(100.f);

    // Création de la fenêtre SFML
    sf::RenderWindow window( 
		// Taille de la fenêtre (largeur, hauteur) et titre
        sf::VideoMode({ 1000, 800 }), "Jeu de la Vie" );

    // Maintien de la fenêtre ouverte jusqu'à ce que l'utilisateur la ferme
    while (window.isOpen())
    {
        // Gestion des événements
        while (const std::optional event = window.pollEvent())
        {
            // Fermeture de la fenêtre si l'utilisateur clique sur la croix
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        // Effacement de la fenêtre et dessin de la grille
        window.clear(sf::Color(40, 40, 40));

        affichage.dessiner(window, grille);

        // Affichage du contenu de la fenêtre
        window.display();

    }
	

    return 0;
}
