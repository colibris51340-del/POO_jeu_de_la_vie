#include "../include/Projet_POO.h"

#ifdef AVEC_SFML
#include "../include/SFML.h"
#endif

#include <charconv>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace fs = std::filesystem;

namespace {

int lireNombre(const char* texte, const char* message) {
    std::istringstream lecture(texte);
    int nombre;
    char reste;

    if (!(lecture >> nombre) || nombre < 0 || (lecture >> reste)) {
        throw std::invalid_argument(message);
    }

    return nombre;
}

std::string nomGeneration(int generation) {
    return "generation_" + std::to_string(generation) + ".txt";
}

void retirerAnciennesGenerations(const fs::path& dossier, int derniereGeneration) {
    // Après un essai plus court, on retire les anciennes sorties en trop.
    const std::string prefixe = "generation_";

    for (const auto& entree : fs::directory_iterator(dossier)) {
        const std::string nom = entree.path().stem().string();
        if (!nom.starts_with(prefixe) || entree.path().extension() != ".txt"
            || !fs::is_regular_file(entree.symlink_status())) {
            continue;
        }

        const std::string numero = nom.substr(prefixe.size());
        const char* fin = numero.data() + numero.size();
        int generation = 0;
        const auto resultat = std::from_chars(numero.data(), fin, generation);

        if (resultat.ec == std::errc{} && resultat.ptr == fin
            && generation > derniereGeneration
            && entree.path().filename() == nomGeneration(generation)) {
            fs::remove(entree.path());
        }
    }
}

void executerConsole(Jeu& jeu, const fs::path& cheminFichier) {
    // Création du dossier de sortie à côté de la grille initiale
    const fs::path dossierSortie = cheminFichier.parent_path()
        / (cheminFichier.filename().string() + "_out");
    fs::create_directories(dossierSortie);

    EnregistrementGrille enregistrement;

    // À chaque tour, on enregistre la génération qui vient d'être calculée.
    while (!jeu.estTermine()) {
        jeu.avancer();

        const fs::path sortie = dossierSortie / nomGeneration(jeu.getNbGenerations());

        if (fs::exists(sortie) && fs::equivalent(sortie, cheminFichier)) {
            throw std::runtime_error("Le fichier de sortie correspond au fichier d'entree");
        }

        if (!enregistrement.enregistrerGrille(jeu.getGrille(), sortie.string())) {
            throw std::runtime_error("Impossible d'enregistrer : " + sortie.string());
        }
    }

    retirerAnciennesGenerations(dossierSortie, jeu.getNbGenerations());
    std::cout << "Generations enregistrees dans : " << dossierSortie.string() << '\n';
}

}

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 5) {
        std::cerr << "Utilisation : Projet_POO <grille> [nombre_max] "
                  << "[console|graphique] [delai_ms]\n";
        return 1;
    }

    try {
        // Le fichier de départ est passé en argument.
        const std::string cheminFichier = argv[1];
        const int nbGen = argc >= 3
            ? lireNombre(argv[2], "Nombre de generations invalide") : 100;
        const std::string mode = argc >= 4 ? argv[3] : "console";

        if (mode != "console" && mode != "graphique") {
            throw std::invalid_argument("Le mode doit etre console ou graphique");
        }

        const int delaiMs = argc >= 5
            ? lireNombre(argv[4], "Delai invalide") : 250;
        if (argc >= 5 && (mode != "graphique" || delaiMs == 0)) {
            throw std::invalid_argument("Le delai doit etre positif et reserve au mode graphique");
        }

        // Chargement de la grille initiale et création du jeu
        GrilleInitiale grilleInitiale;
        Grille grille = grilleInitiale.chargerGrille(cheminFichier);
        ReglesConway regles;
        Jeu jeu(std::move(grille), regles, nbGen);

        if (mode == "console") {
            executerConsole(jeu, cheminFichier);
        }
        else {
#ifdef AVEC_SFML
            Affichage affichage;
            affichage.afficherPartie(jeu, delaiMs);
#else
            throw std::runtime_error("Le mode graphique n'a pas ete compile avec SFML");
#endif
        }

        std::cout << "Nombre de generations calculees : "
                  << jeu.getNbGenerations() << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }

    return 0;
}
