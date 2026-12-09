
#include "../include/AffichageGrille.h"

AffichageGrille::AffichageGrille(float taille)
    : tailleCase(taille)
{
}

// Méthode pour dessiner la grille sur la fenêtre SFML
void AffichageGrille::dessiner(
    sf::RenderWindow& fenetre,
    const Grille& grille
) {
	// Calcul de la taille des cases en fonction de la taille de la fenêtre 
    // et du nombre de lignes et colonnes
    float largeurFenetre =
        static_cast<float>(fenetre.getSize().x);

    float hauteurFenetre =
        static_cast<float>(fenetre.getSize().y);

    float largeurCase =
        largeurFenetre / grille.getNbColonnes();

    float hauteurCase =
        hauteurFenetre / grille.getNbLignes();

	// Parcours de chaque cellule de la grille pour la dessiner
    for (int ligne = 0; ligne < grille.getNbLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getNbColonnes(); ++colonne) {

            sf::RectangleShape cellule;

			// Définition de la taille de la cellule
            cellule.setSize({
                largeurCase,
                hauteurCase
                });

			// Positionnement de la cellule dans la fenêtre
            cellule.setPosition({
                colonne * largeurCase,
                ligne * hauteurCase
                });

			// Définition de la couleur de la cellule en fonction de son état
            if (grille.getCellule(ligne, colonne)) {
                cellule.setFillColor(sf::Color::Green);
            }
            else {
                cellule.setFillColor(sf::Color::White);
            }

			// Définition de l'épaisseur et de la couleur du contour de la cellule
            cellule.setOutlineThickness(1.f);
            cellule.setOutlineColor(sf::Color::Black);

            fenetre.draw(cellule);
        }
    }
}