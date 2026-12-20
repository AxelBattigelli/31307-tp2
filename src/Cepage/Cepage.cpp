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

bool Cepage::aParents() const
{
    return !parentGauche.empty() && !parentDroit.empty();
}

bool cepageAvant(const Cepage &a, const Cepage &b)
{
    return clefDe(a.nom) < clefDe(b.nom);
}

Cepage sondeCepage(const std::string &nom)
{
    Cepage sonde;
    sonde.nom = nom;
    return sonde;
}
