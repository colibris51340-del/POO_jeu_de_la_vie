#pragma once

#include <iostream>
#include <vector>
#include <string>

#include "Grille.h"

class GrilleInitiale {
public:
	Grille chargerGrille(const std::string& chemin);
};
