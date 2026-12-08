
#include "../include/AffichageGrille.h"

AffichageGrille::AffichageGrille(float taille)
    : tailleCase(taille)
{
}

void AffichageGrille::dessiner(
    sf::RenderWindow& fenetre,
    const Grille& grille
) {

    float largeurFenetre =
        static_cast<float>(fenetre.getSize().x);

    float hauteurFenetre =
        static_cast<float>(fenetre.getSize().y);

    float largeurCase =
        largeurFenetre / grille.getNbColonnes();

    float hauteurCase =
        hauteurFenetre / grille.getNbLignes();

    for (int ligne = 0; ligne < grille.getNbLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getNbColonnes(); ++colonne) {

            sf::RectangleShape cellule;

            cellule.setSize({
                largeurCase,
                hauteurCase
                });

            cellule.setPosition({
                colonne * largeurCase,
                ligne * hauteurCase
                });

            if (grille.getCellule(ligne, colonne)) {
                cellule.setFillColor(sf::Color::Green);
            }
            else {
                cellule.setFillColor(sf::Color::White);
            }

            cellule.setOutlineThickness(1.f);
            cellule.setOutlineColor(sf::Color::Black);

            fenetre.draw(cellule);
        }
    }
}