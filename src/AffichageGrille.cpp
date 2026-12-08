
#include "../include/AffichageGrille.h"

AffichageGrille::AffichageGrille(float taille)
{
    tailleCase = taille;
}

void AffichageGrille::dessiner(sf::RenderWindow& fenetre, const Grille& grille)
{
    sf::RectangleShape rectangle;

    rectangle.setSize(
        sf::Vector2f(tailleCase, tailleCase)
    );

    rectangle.setFillColor(sf::Color::White);
    rectangle.setOutlineColor(sf::Color::Black);
    rectangle.setOutlineThickness(1.f);

    for (int ligne = 0; ligne < grille.getNbLignes(); ligne++)
    {
        for (int colonne = 0; colonne < grille.getNbColonnes(); colonne++)
        {
            rectangle.setPosition(
                sf::Vector2f(
                    colonne * tailleCase,
                    ligne * tailleCase
                )
            );

            fenetre.draw(rectangle);
        }
    }
}
