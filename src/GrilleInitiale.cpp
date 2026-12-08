#include "../include/GrilleInitiale.h"

#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

Grille GrilleInitiale::chargerGrille(const std::filesystem::path& chemin)
{
    // Ouverture du fichier
    std::ifstream fichier(chemin);

    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin.string());
    }

    // Les deux dimensions doivent être seules sur la première ligne.
    std::string ligne;
    if (!std::getline(fichier, ligne)) {
        throw std::runtime_error("Le fichier de grille est vide");
    }

    std::istringstream entete(ligne);
    int nbLignes, nbColonnes;
    std::string reste;

    if (!(entete >> nbLignes >> nbColonnes)
        || nbLignes <= 0 || nbColonnes <= 0 || (entete >> reste)) {
        throw std::runtime_error("Dimensions de la grille invalides");
    }

    Grille grille(nbLignes, nbColonnes);
    const auto largeur = static_cast<std::size_t>(nbColonnes);

    for (int i = 0; i < nbLignes; i++) {
        if (!std::getline(fichier, ligne)) {
            throw std::runtime_error("Il manque des lignes dans la grille");
        }

        // On accepte le format du sujet (0 1 0) et les anciennes lignes (010).
        std::istringstream lectureLigne(ligne);
        std::string etats;
        lectureLigne >> etats;

        if (etats.size() == 1 && nbColonnes > 1) {
            for (int j = 1; j < nbColonnes; j++) {
                std::string etat;
                if (!(lectureLigne >> etat) || etat.size() != 1) {
                    throw std::runtime_error("Format de grille invalide");
                }
                etats += etat;
            }
        }

        if (etats.size() != largeur || (lectureLigne >> reste)) {
            throw std::runtime_error("Nombre de colonnes invalide");
        }

        for (int j = 0; j < nbColonnes; j++) {
            if (etats[j] != '0' && etats[j] != '1') {
                throw std::runtime_error("Une cellule doit valoir 0 ou 1");
            }
            grille.setCellule(i, j, etats[j] == '1');
        }
    }

    // Des lignes vides à la fin sont acceptées.
    if (fichier >> reste) {
        throw std::runtime_error("Le fichier contient des cellules supplementaires");
    }

    if (fichier.bad()) {
        throw std::runtime_error("Erreur pendant la lecture de la grille");
    }

    return grille;
}
