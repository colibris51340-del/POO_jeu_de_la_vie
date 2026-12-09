#include "../include/Jeu.h"
#include "../include/ReglesConway.h"

#include <exception>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

// je crée une grille à partir de lignes de 0 et de 1
Grille creerGrille(std::initializer_list<std::string_view> lignes) {
    // le nb de lignes vient de la liste et le nb de colonnes de la première ligne
    Grille grille(
        static_cast<int>(lignes.size()),
        static_cast<int>(lignes.begin()->size())
    );

    // ligne garde la position de la ligne qu'on est en train de remplir
    int ligne = 0;
    for (std::string_view etats : lignes) {
        for (int colonne = 0; colonne < grille.getNbColonnes(); colonne++) {
            // le 1 représente une cellule vivante
            grille.setCellule(ligne, colonne, etats[colonne] == '1');
        }
        ligne++;
    }

    return grille;
}

// si une vérification rate je signale l'erreur même avec une compilation optimisée
void verifier(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

// je compare la taille puis l'état de chaque cellule
void verifierGrille(const Grille& grille, const Grille& attendue) {
    verifier(
        grille.getNbLignes() == attendue.getNbLignes()
        && grille.getNbColonnes() == attendue.getNbColonnes(),
        "Les dimensions des grilles sont differentes"
    );

    for (int ligne = 0; ligne < attendue.getNbLignes(); ligne++) {
        for (int colonne = 0; colonne < attendue.getNbColonnes(); colonne++) {
            if (grille.getCellule(ligne, colonne)
                != attendue.getCellule(ligne, colonne)) {
                // j'ajoute 1 aux indices pr afficher les positions en partant de 1
                throw std::runtime_error(
                    "Etat incorrect a la ligne " + std::to_string(ligne + 1)
                    + ", colonne " + std::to_string(colonne + 1)
                );
            }
        }
    }
}

// je donne la grille de départ celle attendue et le nb de tours
void verifierGrilleApresGenerations(
    Grille grilleInitiale,
    const Grille& grilleAttendue,
    int nbGenerations
) {
    ReglesConway regles;
    // je fixe la limite au nb de tours demandé par le test
    Jeu jeu(std::move(grilleInitiale), regles, nbGenerations);

    for (int generation = 0; generation < nbGenerations; generation++) {
        jeu.avancer();
    }

    // je compare le résultat du jeu avec la grille attendue
    verifierGrille(jeu.getGrille(), grilleAttendue);
}

void testerClignotant() {
    // le clignotant passe à la verticale puis revient à l'horizontale
    verifierGrilleApresGenerations(
        creerGrille({"000", "111", "000"}),
        creerGrille({"010", "010", "010"}),
        1
    );

    verifierGrilleApresGenerations(
        creerGrille({"000", "111", "000"}),
        creerGrille({"000", "111", "000"}),
        2
    );
}

void testerBlocStable() {
    // le bloc reste pareil donc le jeu doit s'arrêter avant la limite
    ReglesConway regles;
    Jeu jeu(creerGrille({"0000", "0110", "0110", "0000"}), regles, 10);

    jeu.avancer();

    verifierGrille(jeu.getGrille(), creerGrille({"0000", "0110", "0110", "0000"}));
    verifier(jeu.estTermine(), "Le jeu devrait s'arreter sur un bloc stable");
    verifier(jeu.getNbGenerations() == 1, "Le bloc devrait etre stable apres un tour");
}

void testerLimiteGenerations() {
    // le motif peut encore changer mais on fixe la limite à un seul tour
    ReglesConway regles;
    Jeu jeu(creerGrille({"000", "111", "000"}), regles, 1);

    jeu.avancer();

    verifierGrille(jeu.getGrille(), creerGrille({"010", "010", "010"}));
    verifier(jeu.estTermine(), "La limite d'une generation devrait etre atteinte");

    // un appel en plus doit garder la même grille et le même compteur
    jeu.avancer();
    verifierGrille(jeu.getGrille(), creerGrille({"010", "010", "010"}));
    verifier(jeu.getNbGenerations() == 1, "Le compteur a avance apres l'arret");
}

void testerCoins() {
    // sur cette grille pleine de 3 par 3 seuls les coins ont 3 voisines
    verifierGrilleApresGenerations(
        creerGrille({"111", "111", "111"}),
        creerGrille({"101", "000", "101"}),
        1
    );
}

// Le main exécute tous les tests et affiche le résultat.
int main() {
    // je garde le nom du test pr indiquer lequel a raté
    const char* testEnCours = "clignotant";

    try {
        testerClignotant();
        testEnCours = "bloc stable";
        testerBlocStable();
        testEnCours = "limite de generations";
        testerLimiteGenerations();
        testEnCours = "voisinage dans les coins";
        testerCoins();
    }
    catch (const std::exception& erreur) {
        std::cerr << "Test " << testEnCours << " : " << erreur.what() << '\n';
        // le code 1 indique que le test a raté
        return 1;
    }

    std::cout << "Les 4 tests sont passés.\n";
    return 0;
}
