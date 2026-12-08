#pragma once

#include <filesystem>

#include "Grille.h"

class GrilleInitiale {
public:
	Grille chargerGrille(const std::filesystem::path& chemin);
};
