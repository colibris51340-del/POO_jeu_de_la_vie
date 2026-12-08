#include "../include/Projet_POO.h"

#ifdef AVEC_SFML
#include "../include/SFML.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window/Clipboard.hpp>
#include <optional>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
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

constexpr int generationsParDefaut = 100;
constexpr int delaiParDefautMs = 250;

#ifdef AVEC_SFML

void chargerPolice(sf::Font& police) {
    // SFML charge un fichier de police. On utilise celui installé par le système.
#ifdef _WIN32
    wchar_t dossierWindows[MAX_PATH];
    const UINT longueur = GetWindowsDirectoryW(dossierWindows, MAX_PATH);
    if (longueur > 0 && longueur < MAX_PATH) {
        const fs::path dossierPolices = fs::path(dossierWindows) / "Fonts";
        if (police.openFromFile(dossierPolices / "segoeui.ttf")
            || police.openFromFile(dossierPolices / "arial.ttf")) {
            return;
        }
    }
#else
    for (const fs::path& fichier : {
        fs::path("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"),
        fs::path("/usr/share/fonts/TTF/DejaVuSans.ttf"),
        fs::path("/System/Library/Fonts/Supplemental/Arial.ttf")
    }) {
        if (fs::exists(fichier) && police.openFromFile(fichier)) {
            return;
        }
    }
#endif

    throw std::runtime_error("Impossible de charger une police pour la fenetre de saisie");
}

fs::path preparerChemin(const std::u32string& saisie) {
    const auto debut = saisie.find_first_not_of(U" \t\r\n");
    if (debut == std::u32string::npos) {
        throw std::runtime_error("Saisis le chemin du fichier de grille.");
    }

    const auto fin = saisie.find_last_not_of(U" \t\r\n");
    std::u32string chemin = saisie.substr(debut, fin - debut + 1);

    // Sous Windows, « Copier en tant que chemin d'accès » ajoute des guillemets.
    if (chemin.size() >= 2 && chemin.front() == U'"' && chemin.back() == U'"') {
        chemin = chemin.substr(1, chemin.size() - 2);
    }

    return fs::path(chemin);
}

std::optional<Grille> demanderGrille() {
    sf::Font police;
    chargerPolice(police);

    sf::RenderWindow fenetre(
        sf::VideoMode({880, 230}), "Jeu de la Vie - Grille de depart",
        sf::Style::Titlebar | sf::Style::Close
    );
    if (!fenetre.isOpen()) {
        throw std::runtime_error("Impossible d'ouvrir la fenetre de saisie");
    }
    fenetre.setFramerateLimit(60);

    sf::Text titre(police, "Tape ou colle le chemin du fichier de grille", 24);
    titre.setPosition({24.f, 24.f});

    sf::RectangleShape champ({832.f, 50.f});
    champ.setPosition({24.f, 75.f});
    champ.setFillColor(sf::Color(50, 50, 55));
    champ.setOutlineThickness(1.f);
    champ.setOutlineColor(sf::Color(130, 155, 190));

    sf::Text cheminAffiche(police, "", 20);
    cheminAffiche.setPosition({36.f, 86.f});

    sf::Text aide(police, U"Entr\u00e9e : lancer     Ctrl+V : coller     \u00c9chap : fermer", 17);
    aide.setPosition({24.f, 143.f});

    sf::Text erreur(police, "", 17);
    erreur.setPosition({24.f, 180.f});
    erreur.setFillColor(sf::Color(255, 145, 145));

    std::u32string saisie;
    GrilleInitiale chargeur;

    while (fenetre.isOpen()) {
        while (const auto event = fenetre.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                return std::nullopt;
            }

            if (const auto* touche = event->getIf<sf::Event::KeyPressed>()) {
                if (touche->code == sf::Keyboard::Key::Escape) {
                    return std::nullopt;
                }
                else if (touche->code == sf::Keyboard::Key::Backspace && !saisie.empty()) {
                    saisie.pop_back();
                    erreur.setString("");
                }
                else if (touche->control && touche->code == sf::Keyboard::Key::V) {
                    // Le collage remplace le chemin, ce qui facilite un nouvel essai.
                    saisie = sf::Clipboard::getString().toUtf32();
                    const auto fin = saisie.find_first_of(U"\r\n");
                    if (fin != std::u32string::npos) {
                        saisie.erase(fin);
                    }
                    erreur.setString("");
                }
                else if (touche->code == sf::Keyboard::Key::Enter) {
                    try {
                        const fs::path chemin = preparerChemin(saisie);
                        std::error_code codeErreur;
                        if (!fs::is_regular_file(chemin, codeErreur)) {
                            throw std::runtime_error("Fichier introuvable ou inaccessible.");
                        }

                        return chargeur.chargerGrille(chemin);
                    }
                    catch (const std::exception& e) {
                        // La fenêtre reste ouverte pour corriger le chemin.
                        erreur.setString(e.what());
                    }
                }
            }
            else if (const auto* texte = event->getIf<sf::Event::TextEntered>()) {
                if (texte->unicode >= U' ' && texte->unicode != U'\x7f') {
                    saisie += texte->unicode;
                    erreur.setString("");
                }
            }
        }

        // Les chemins longs restent entiers. On affiche leur fin dans le champ.
        const auto debut = saisie.size() > 90 ? saisie.size() - 90 : 0;
        std::u32string apercu = saisie.substr(debut) + U"|";
        cheminAffiche.setString(sf::String(apercu));
        while (apercu.size() > 1 && cheminAffiche.getLocalBounds().size.x > 804.f) {
            apercu.erase(0, 1);
            cheminAffiche.setString(sf::String(apercu));
        }

        fenetre.clear(sf::Color(35, 35, 40));
        fenetre.draw(titre);
        fenetre.draw(champ);
        fenetre.draw(cheminAffiche);
        fenetre.draw(aide);
        fenetre.draw(erreur);
        fenetre.display();
    }

    return std::nullopt;
}

#endif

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
    try {
#ifdef AVEC_SFML
        // Depuis Visual Studio, un lancement sans argument ouvre la saisie.
        if (argc == 1) {
            auto grille = demanderGrille();
            if (!grille) {
                return 0;
            }

            ReglesConway regles;
            Jeu jeu(std::move(*grille), regles, generationsParDefaut);
            Affichage affichage;
            affichage.afficherPartie(jeu, delaiParDefautMs);
            return 0;
        }
#endif

        if (argc < 2 || argc > 5) {
            std::cerr << "Utilisation : Projet_POO <grille> [nombre_max] "
                      << "[console|graphique] [delai_ms]\n";
            return 1;
        }

        // Le fichier de départ est passé en argument.
        const std::string cheminFichier = argv[1];
        const int nbGen = argc >= 3
            ? lireNombre(argv[2], "Nombre de generations invalide") : generationsParDefaut;
        const std::string mode = argc >= 4 ? argv[3] : "console";

        if (mode != "console" && mode != "graphique") {
            throw std::invalid_argument("Le mode doit etre console ou graphique");
        }

        const int delaiMs = argc >= 5
            ? lireNombre(argv[4], "Delai invalide") : delaiParDefautMs;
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
