/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Fiche d'un cépage
*/

#pragma once

#include <string>

/**
 * @file Cepage.hpp
 * @brief Fiche d'un cépage du catalogue.
 */

/**
 * @struct Cepage
 * @brief Un cépage du catalogue.
 *
 * Les parents sont des noms, pas des pointeurs : la généalogie est
 * reconstruite à part, dans un arbre binaire qui n'est pas l'arbre de
 * recherche. Mélanger les deux m'aurait donné un fils gauche qui
 * signifie tantôt « plus petit » tantôt « parent ».
 */
struct Cepage {
    std::string nom;          /**< Nom du cépage. */
    std::string couleur;      /**< Couleur, blanc ou rouge dans l'exemple. */
    std::string parentGauche; /**< Premier parent, vide pour un ancêtre. */
    std::string parentDroit;  /**< Second parent, vide pour un ancêtre. */
    std::string note;         /**< Note libre, souvent la source de la parenté. */

    /**
     * @brief Indique si les deux parents sont renseignés.
     * @return Vrai si parentGauche et parentDroit ne sont pas vides.
     */
    [[nodiscard]] auto aParents() const -> bool;
};

/**
 * @brief Comparateur du catalogue : ordre des noms, accents rabattus.
 * @param premier Premier cépage.
 * @param second Second cépage.
 * @return Vrai si le nom de premier se classe avant celui de second.
 */
auto cepageAvant(const Cepage &premier, const Cepage &second) -> bool;

/**
 * @brief Fiche minimale pour chercher un nom dans l'arbre.
 * @param nom Nom cherché. Les autres champs restent vides.
 * @return Une fiche dont seul le nom est rempli.
 */
auto sondeCepage(const std::string &nom) -> Cepage;
