# On lance le programme avec une grille au format du sujet.
file(MAKE_DIRECTORY "${DOSSIER}")
set(entree "${DOSSIER}/clignotant.txt")
set(sortie "${entree}_out")
set(grilleHorizontale "3 3\n0 0 0\n1 1 1\n0 0 0\n")
set(grilleVerticale "3 3\n0 1 0\n0 1 0\n0 1 0\n")
file(WRITE "${entree}" "${grilleHorizontale}")

function(lancer_console generations)
    execute_process(
        COMMAND "${PROGRAMME}" "${entree}" "${generations}" console
        RESULT_VARIABLE codeRetour
        ERROR_VARIABLE erreur
        TIMEOUT 10
    )

    if(NOT "${codeRetour}" STREQUAL "0")
        message(FATAL_ERROR "Le mode console a échoué : ${codeRetour}\n${erreur}")
    endif()
endfunction()

function(verifier_fichier chemin attendu)
    file(READ "${chemin}" contenu)
    string(REPLACE "\r\n" "\n" contenu "${contenu}")
    if(NOT "${contenu}" STREQUAL "${attendu}")
        message(FATAL_ERROR "Contenu incorrect dans ${chemin}")
    endif()
endfunction()

lancer_console(2)
verifier_fichier("${entree}" "${grilleHorizontale}")
verifier_fichier("${sortie}/generation_1.txt" "${grilleVerticale}")
verifier_fichier("${sortie}/generation_2.txt" "${grilleHorizontale}")

# Un essai plus court ne doit pas laisser une ancienne génération en trop.
file(WRITE "${sortie}/notes.txt" "Notes\n")
lancer_console(1)
verifier_fichier("${entree}" "${grilleHorizontale}")
verifier_fichier("${sortie}/generation_1.txt" "${grilleVerticale}")
verifier_fichier("${sortie}/notes.txt" "Notes\n")
if(EXISTS "${sortie}/generation_2.txt")
    message(FATAL_ERROR "L'ancienne génération 2 est encore présente")
endif()
