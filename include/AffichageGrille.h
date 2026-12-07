
#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

#include "Grille.h"

class AffichageGrille
{
private:
    float tailleCase;

public:
    AffichageGrille(float taille);

    void dessiner(
        sf::RenderWindow& fenetre,
        const Grille& grille
    );
};
