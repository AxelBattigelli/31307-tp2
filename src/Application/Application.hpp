/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Déclaration du lancement de l'application
*/

#pragma once

/**
 * @file Application.hpp
 * @brief Lancement du menu, ou des contrôles internes.
 */

/**
 * @brief Lance le domaine.
 * @param argc Nombre d'arguments, comme pour main.
 * @param argv Arguments. `--verifier` lance les contrôles sans menu.
 * @return 0 si tout s'est bien passé, 1 si une vérification a échoué.
 */
auto lancer(int argc, char *const *argv) -> int;
