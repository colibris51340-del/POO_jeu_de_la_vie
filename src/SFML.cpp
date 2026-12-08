#include "../include/SFML.h"
#include "../include/AffichageGrille.h"
#include "../include/Jeu.h"

#include <SFML/System/Clock.hpp>

#include <algorithm>
#include <limits>
#include <string>

namespace {

std::string titreFenetre(int delaiMs) {
    return "Jeu de la Vie - " + std::to_string(delaiMs) + " ms - Haut/Bas : vitesse";
}

}

void Affichage::afficherPartie(Jeu& jeu, int delaiMs) const {
    AffichageGrille affichage;

    // Ouverture de la fenêtre sur la grille de départ
    sf::RenderWindow window(sf::VideoMode({1000, 800}), titreFenetre(delaiMs));
    window.setFramerateLimit(60);
    sf::Clock horloge;

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }
            else if (const auto* taille = event->getIf<sf::Event::Resized>()) {
                // On adapte la vue à la nouvelle taille de la fenêtre.
                if (taille->size.x > 0 && taille->size.y > 0) {
                    window.setView(sf::View(sf::FloatRect(
                        {0.f, 0.f},
                        {static_cast<float>(taille->size.x), static_cast<float>(taille->size.y)}
                    )));
                }
            }
            else if (const auto* touche = event->getIf<sf::Event::KeyPressed>()) {
                // Haut accélère la simulation. Bas la ralentit.
                if (touche->code == sf::Keyboard::Key::Up) {
                    delaiMs = std::max(1, delaiMs - 50);
                    window.setTitle(titreFenetre(delaiMs));
                }
                else if (touche->code == sf::Keyboard::Key::Down
                    && delaiMs <= std::numeric_limits<int>::max() - 50) {
                    delaiMs += 50;
                    window.setTitle(titreFenetre(delaiMs));
                }
            }
        }

        if (!window.isOpen()) {
            break;
        }

        // On affiche la grille actuelle avant de passer à la suivante.
        window.clear(sf::Color(40, 40, 40));
        affichage.dessiner(window, jeu.getGrille());
        window.display();

        if (horloge.getElapsedTime() >= sf::milliseconds(delaiMs)) {
            if (jeu.estTermine()) {
                // La dernière génération a eu le temps d'être affichée.
                window.close();
            }
            else {
                jeu.avancer();
                horloge.restart();
            }
        }
    }
}
