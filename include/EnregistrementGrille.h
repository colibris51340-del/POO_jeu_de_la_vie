
#pragma once

#include <string>

class Grille;

class EnregistrementGrille {
    public:
        bool enregistrerGrille(
            const Grille& grille,
            const std::string& chemin
        ) const;
};
