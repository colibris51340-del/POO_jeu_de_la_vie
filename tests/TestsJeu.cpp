#include "../include/Jeu.h"
#include "../include/ReglesConway.h"

#include <exception>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

// Je remplis la grille avec les 0 et les 1 de chaque ligne.
Grille creerGrille(std::initializer_list<std::string_view> lignes) {
    Grille grille(
        static_cast<int>(lignes.size()),
        static_cast<int>(lignes.begin()->size())
    );

    int ligne = 0;
    for (std::string_view etats : lignes) {
        for (int colonne = 0; colonne < grille.getNbColonnes(); colonne++) {
            grille.setCellule(ligne, colonne, etats[colonne] == '1');
        }
        ligne++;
    }

    return grille;
}

// Même en Release, une vérification qui échoue arrête le test.
void verifier(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

// Je compare les dimensions puis l'état de chaque cellule.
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
                throw std::runtime_error(
                    "Etat incorrect a la ligne " + std::to_string(ligne + 1)
                    + ", colonne " + std::to_string(colonne + 1)
                );
            }
        }
    }
}

// Je peux donner une grille attendue et le nombre de générations à vérifier.
void verifierGrilleApresGenerations(
    Grille grilleInitiale,
    const Grille& grilleAttendue,
    int nbGenerations
) {
    ReglesConway regles;
    Jeu jeu(std::move(grilleInitiale), regles, nbGenerations);

    for (int generation = 0; generation < nbGenerations; generation++) {
        jeu.avancer();
    }

    verifierGrille(jeu.getGrille(), grilleAttendue);
}

void testerClignotant() {
    // Le clignotant passe à la verticale puis revient à l'horizontale.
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
    // Le bloc ne change pas. Le jeu doit donc s'arrêter avant la limite.
    ReglesConway regles;
    Jeu jeu(creerGrille({"0000", "0110", "0110", "0000"}), regles, 10);

    jeu.avancer();

    verifierGrille(jeu.getGrille(), creerGrille({"0000", "0110", "0110", "0000"}));
    verifier(jeu.estTermine(), "Le jeu devrait s'arreter sur un bloc stable");
    verifier(jeu.getNbGenerations() == 1, "Le bloc devrait etre stable apres un tour");
}

void testerLimiteGenerations() {
    // Le motif évolue encore, mais la limite est fixée à une génération.
    ReglesConway regles;
    Jeu jeu(creerGrille({"000", "111", "000"}), regles, 1);

    jeu.avancer();

    verifierGrille(jeu.getGrille(), creerGrille({"010", "010", "010"}));
    verifier(jeu.estTermine(), "La limite d'une generation devrait etre atteinte");

    // Un appel de plus ne doit plus changer la grille ni le compteur.
    jeu.avancer();
    verifierGrille(jeu.getGrille(), creerGrille({"010", "010", "010"}));
    verifier(jeu.getNbGenerations() == 1, "Le compteur a avance apres l'arret");
}

void testerCoins() {
    // Dans une grille pleine, seuls les quatre coins ont trois voisins.
    verifierGrilleApresGenerations(
        creerGrille({"111", "111", "111"}),
        creerGrille({"101", "000", "101"}),
        1
    );
}

// Le main exécute tous les tests et affiche le résultat.
int main() {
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
        return 1;
    }

    std::cout << "Les 4 tests sont passés.\n";
    return 0;
}
