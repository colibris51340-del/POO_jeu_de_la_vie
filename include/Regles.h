#pragma once

// Classe de base pour les règles du jeu
class Regles {
public:
    // Permet de détruire correctement les objets des classes dérivées
    virtual ~Regles() = default;

    // Chaque classe de règles doit définir cette méthode
    // Elle reçoit l'état actuel et le nombre de voisins vivants
    // Elle renvoie le prochain état de la cellule
    virtual bool calculerEtat(
        bool vivante,
        int nbVoisinsVivants
    ) const = 0;
};