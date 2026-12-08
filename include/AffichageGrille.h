#pragma once

#include <SFML/Graphics.hpp>

#include "Grille.h"

class AffichageGrille
{
public:
    void dessiner(sf::RenderWindow& fenetre, const Grille& grille) const;
};
