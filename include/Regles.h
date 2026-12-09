#pragma once

// classe de base pr les règles du jeu
class Regles {
public:
    // sert à détruire une règle même si on la manipule via la classe de base
    virtual ~Regles() = default;

    // chaque règle définit sa version de cette méthode
    // vivante c'est l'état actuel et nbvoisinsvivants c'est le nb autour
    // le résultat dit si la cellule sera vivante au prochain tour
    virtual bool calculerEtat(
        bool vivante,
        int nbVoisinsVivants
    ) const = 0;
};