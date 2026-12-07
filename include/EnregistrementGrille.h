#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <fstream>

#include "Grille.h"


// Enregistrement d'une génération
bool enregistrerGrille(const std::string& chemin, const Grille& grille);