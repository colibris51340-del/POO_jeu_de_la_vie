
#include "../include/AffichageGrille.h"

AffichageGrille::AffichageGrille(float taille)
    : tailleCase(taille)
{
}

void AffichageGrille::dessiner(
    sf::RenderWindow& fenetre,
    const Grille& grille
)
{
    sf::RectangleShape rectangle;

    // Dimensions de chaque case
    rectangle.setSize(
        sf::Vector2f(tailleCase, tailleCase)
    );

    // Contour des cases
    rectangle.setOutlineColor(sf::Color::Black);
    rectangle.setOutlineThickness(1.f);

    // Parcours de toutes les lignes
    for (int ligne = 0; ligne < grille.getNbLignes(); ligne++)
    {
        // Parcours de toutes les colonnes
        for (int colonne = 0;
            colonne < grille.getNbColonnes();
            colonne++)
        {
            // Récupération de l'état de la cellule
            bool vivante = grille.getCellule(ligne, colonne);

            // Choix de la couleur selon l'état
            if (vivante)
            {
                rectangle.setFillColor(
                    sf::Color(60, 190, 110)
                );
            }
            else
            {
                rectangle.setFillColor(
                    sf::Color::White
                );
            }

            // Positionnement du rectangle
            rectangle.setPosition(
                sf::Vector2f(
                    colonne * tailleCase,
                    ligne * tailleCase
                )
            );

            // Dessin dans la fenêtre SFML
            fenetre.draw(rectangle);
        }
    }
}
