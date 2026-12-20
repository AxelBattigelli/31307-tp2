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
    actif_ = actif;
}

auto JournalPasAPas::actif() const -> bool
{
    return actif_;
}

void JournalPasAPas::basculer()
{
    actif_ = !actif_;
}

void JournalPasAPas::operation(const std::string &titre)
{
    if (!actif_) {
        return;
    }
    etape_ = 0;
    std::cout << "\n· " << titre << "\n";
}

void JournalPasAPas::pas(const std::string &message)
{
    if (!actif_) {
        return;
    }
    ++etape_;
    std::cout << "  pas " << etape_ << ". " << message << "\n";
}

SilenceJournal::SilenceJournal(JournalPasAPas &journal)
    : journal_(journal), etaitActif_(journal.actif())
{
    journal_.definirActif(false);
}

SilenceJournal::~SilenceJournal()
{
    journal_.definirActif(etaitActif_);
}
