/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation des fiches de cépage
*/

#include "Cepage/Cepage.hpp"

#include "Texte/Texte.hpp"

/**
 * @file Cepage.cpp
 * @brief Implémentation des fiches de cépage.
 */

auto Cepage::aParents() const -> bool
{
    return !parentGauche.empty() && !parentDroit.empty();
}

auto cepageAvant(const Cepage &a, const Cepage &b) -> bool
{
    return clefDe(a.nom) < clefDe(b.nom);
}

auto sondeCepage(const std::string &nom) -> Cepage
{
    Cepage sonde;
    sonde.nom = nom;
    return sonde;
}
