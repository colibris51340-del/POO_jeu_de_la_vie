#include "../include/SFML.h"


void Affichage::afficherGrille(const Grille& grille) const {

	// Création d'une instance de la classe AffichageGrille avec une taille de cellule de 100 pixels
	AffichageGrille affichage(100.f);
	
	// Création d'une fenêtre SFML avec une taille de 1000x800 pixels et un titre
	sf::RenderWindow window(sf::VideoMode({ 1000, 800 }), "Jeu de la Vie");
	
	// Boucle principale pour maintenir la fenêtre ouverte jusqu'à ce que l'utilisateur la ferme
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
}
