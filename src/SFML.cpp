#include "../include/SFML.h"
#include "../include/Jeu.h"
#include "../include/AffichageGrille.h"

#include <optional>
#include <iostream>

void Affichage::afficherJeu(Jeu& jeu) const
{
    const float tailleCase = 20.f;

    // Dimensions de la fenêtre
    sf::RenderWindow fenetre(
        sf::VideoMode({ 1000, 800 }),
        "Jeu de la Vie"
    );

    fenetre.setFramerateLimit(60);

    AffichageGrille affichageGrille(tailleCase);

    sf::Clock horloge;

    // Temps entre deux générations
    const float intervalleGeneration = 0.3f;

    while (fenetre.isOpen())
    {
        // Gestion des événements
        while (const std::optional event = fenetre.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                fenetre.close();
            }
        }

        // Calcul d'une nouvelle génération
        if (!jeu.estTermine() &&
            horloge.getElapsedTime().asSeconds()
            >= intervalleGeneration)
        {
            jeu.avancer();

            std::cout << "Generation affichee : "
                << jeu.getNbGenerations()
                << std::endl;

            horloge.restart();
        }

        // Affichage de la grille actuelle
        fenetre.clear(sf::Color::Black);

        affichageGrille.dessiner(
            fenetre,
            jeu.getGrille()
        );

        fenetre.display();
    }
}
