/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation des fiches de cépage
*/

#include "Cepage/Cepage.hpp"

#include "Texte/Texte.hpp"

#include <string>
#include <utility>

/**
 * @file Cepage.cpp
 * @brief Implémentation des fiches de cépage.
 */

Cepage::Cepage(std::string nom, std::string couleur, std::string parentGauche,
    std::string parentDroit, std::string note)
    : _nom(std::move(nom)), _couleur(std::move(couleur)), _parentGauche(std::move(parentGauche)),
      _parentDroit(std::move(parentDroit)), _note(std::move(note))
{}

auto Cepage::nom() const -> const std::string &
{
    return _nom;
}

auto Cepage::couleur() const -> const std::string &
{
    return _couleur;
}

auto Cepage::parentGauche() const -> const std::string &
{
    return _parentGauche;
}

auto Cepage::parentDroit() const -> const std::string &
{
    return _parentDroit;
}

auto Cepage::note() const -> const std::string &
{
    return _note;
}

void Cepage::definirNom(std::string nom)
{
    _nom = std::move(nom);
}

void Cepage::definirCouleur(std::string couleur)
{
    _couleur = std::move(couleur);
}

void Cepage::definirParentGauche(std::string parentGauche)
{
    _parentGauche = std::move(parentGauche);
}

void Cepage::definirParentDroit(std::string parentDroit)
{
    _parentDroit = std::move(parentDroit);
}

void Cepage::definirNote(std::string note)
{
    _note = std::move(note);
}

auto Cepage::aParents() const -> bool
{
    return !_parentGauche.empty() && !_parentDroit.empty();
}

auto cepageAvant(const Cepage &premier, const Cepage &second) -> bool
{
    return clefDe(premier.nom()) < clefDe(second.nom());
}

auto sondeCepage(const std::string &nom) -> Cepage
{
    Cepage sonde;
    sonde.definirNom(nom);
    return sonde;
}
