#include "../include/AffichageGrille.h"

#include <algorithm>

void AffichageGrille::dessiner(sf::RenderWindow& fenetre, const Grille& grille) const
{
    const int nbLignes = grille.getNbLignes();
    const int nbColonnes = grille.getNbColonnes();

    if (nbLignes <= 0 || nbColonnes <= 0) {
        return;
    }

    // La taille des cases dépend de la vue pour que toute la grille soit visible.
    const sf::Vector2f tailleVue = fenetre.getView().getSize();
    const float tailleCase = std::min(tailleVue.x / nbColonnes, tailleVue.y / nbLignes);
    const float debutX = (tailleVue.x - nbColonnes * tailleCase) / 2.f;
    const float debutY = (tailleVue.y - nbLignes * tailleCase) / 2.f;

    sf::RectangleShape rectangle({tailleCase, tailleCase});
    rectangle.setOutlineColor(sf::Color::Black);
    rectangle.setOutlineThickness(-std::min(1.f, tailleCase / 10.f));

    for (int ligne = 0; ligne < nbLignes; ligne++)
    {
        for (int colonne = 0; colonne < nbColonnes; colonne++)
        {
            rectangle.setPosition({
                debutX + colonne * tailleCase,
                debutY + ligne * tailleCase
            });

            // Les cellules vivantes sont claires, les cellules mortes sont grises.
            if (grille.getCellule(ligne, colonne)) {
                rectangle.setFillColor(sf::Color::White);
            }
            else {
                rectangle.setFillColor(sf::Color(70, 70, 70));
            }

            fenetre.draw(rectangle);
        }
    }
}
