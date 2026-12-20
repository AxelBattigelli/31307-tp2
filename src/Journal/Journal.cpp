/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation du journal pas à pas
*/

#include "Journal/Journal.hpp"

#include <iostream>
#include <string>

/**
 * @file Journal.cpp
 * @brief Implémentation du journal pas à pas.
 */

void JournalPasAPas::definirActif(bool actif)
{
    _actif = actif;
}

auto JournalPasAPas::actif() const -> bool
{
    return _actif;
}

void JournalPasAPas::basculer()
{
    _actif = !_actif;
}

void JournalPasAPas::operation(const std::string &titre)
{
    if (!_actif) {
        return;
    }
    _etape = 0;
    std::cout << "\n· " << titre << "\n";
}

void JournalPasAPas::pas(const std::string &message)
{
    if (!_actif) {
        return;
    }
    ++_etape;
    std::cout << "  pas " << _etape << ". " << message << "\n";
}

SilenceJournal::SilenceJournal(JournalPasAPas &journal)
    : _journal(journal), _etaitActif(journal.actif())
{
    _journal.definirActif(false);
}

SilenceJournal::~SilenceJournal()
{
    _journal.definirActif(_etaitActif);
}
