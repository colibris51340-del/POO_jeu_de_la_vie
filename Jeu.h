#ifndef JEU_H
#define JEU_H

#include "Grille.h"

namespace LogiqueMetier {

class Jeu {
private:
    Grille grille;
    int nbIteration;
    int maxIterations;
    bool grilleStable; // vrai si la grille ne change plus entre deux générations

public:
    Jeu(Grille grilleInitiale, int maxIterations); // démarre le jeu avec une grille et une limite d'itérations

    bool avancer();
    bool estTermine() const;
    
    const Grille& obtenirGrille() const; // donne accès à la grille sans la copier ni permettre sa modification
};

} 

#endif