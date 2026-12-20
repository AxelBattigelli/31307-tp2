/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation de la liste simplement chaînée
*/

#ifndef LISTE_CHAINEE_CPP
#define LISTE_CHAINEE_CPP

#include "ListeChainee/ListeChainee.hpp"

#include "Journal/Journal.hpp"

#include <cstddef>
#include <optional>
#include <sstream>
#include <string>

/**
 * @file ListeChainee.cpp
 * @brief Implémentation de la liste simplement chaînée.
 *
 * Ce fichier est inclus par ListeChainee.hpp : la classe est un
 * modèle, le compilateur a besoin du corps des fonctions.
 */

template<typename T> ListeChainee<T>::Noeud::Noeud(T valeur) : valeur(std::move(valeur)) {}

template<typename T> void ListeChainee<T>::suivre(JournalPasAPas *journal)
{
    journal_ = journal;
}

template<typename T> bool ListeChainee<T>::vide() const
{
    return taille_ == 0;
}

template<typename T> std::size_t ListeChainee<T>::taille() const
{
    return taille_;
}

template<typename T> void ListeChainee<T>::vider()
{
    dire("On lâche la tête " + adresse(tete_.get()) + " : le reste de la chaîne part avec elle.");
    tete_.reset();
    taille_ = 0;
}

template<typename T> void ListeChainee<T>::ajouterDebut(T valeur)
{
    inserer(0, std::move(valeur));
}

template<typename T> void ListeChainee<T>::ajouterFin(T valeur)
{
    inserer(taille_, std::move(valeur));
}

template<typename T> bool ListeChainee<T>::inserer(std::size_t index, T valeur)
{
    if (index > taille_) {
        dire("Index " + std::to_string(index) + " refusé : la liste n'a que "
            + std::to_string(taille_) + " chaînon(s).");
        return false;
    }

    auto nouveau = std::make_unique<Noeud>(std::move(valeur));
    dire("Nouveau chaînon alloué en " + adresse(nouveau.get()) + ", son suivant est encore nul.");

    if (index == 0) {
        dire("Insertion en tête. Le suivant du nouveau chaînon devient l'ancienne tête "
            + adresse(tete_.get()) + ".");
        nouveau->suivant = std::move(tete_);
        dire("La tête de liste pointe maintenant vers " + adresse(nouveau.get()) + ".");
        tete_ = std::move(nouveau);
        ++taille_;
        return true;
    }

    Noeud *courant = tete_.get();
    for (std::size_t i = 0; i + 1 < index; ++i) {
        dire("Avancée " + std::to_string(i) + " → " + std::to_string(i + 1) + " : de "
            + adresse(courant) + " vers " + adresse(courant->suivant.get()) + ".");
        courant = courant->suivant.get();
    }

    dire("On s'arrête après le chaînon " + adresse(courant) + ". Le nouveau doit pointer vers "
        + adresse(courant->suivant.get()) + ".");
    nouveau->suivant = std::move(courant->suivant);
    dire("Puis " + adresse(courant) + " pointe vers le nouveau chaînon " + adresse(nouveau.get())
        + ".");
    courant->suivant = std::move(nouveau);
    ++taille_;
    return true;
}

template<typename T> std::optional<T> ListeChainee<T>::retirer(std::size_t index)
{
    if (index >= taille_) {
        dire("Rien à retirer à l'index " + std::to_string(index) + ".");
        return std::nullopt;
    }

    if (index == 0) {
        dire("Retrait de la tête " + adresse(tete_.get()) + ". La nouvelle tête sera "
            + adresse(tete_->suivant.get()) + ".");
        auto retire = std::move(tete_);
        tete_ = std::move(retire->suivant);
        --taille_;
        return std::move(retire->valeur);
    }

    Noeud *courant = tete_.get();
    for (std::size_t i = 0; i + 1 < index; ++i) {
        dire("Avancée jusqu'au prédécesseur : " + adresse(courant) + " → "
            + adresse(courant->suivant.get()) + ".");
        courant = courant->suivant.get();
    }

    dire("Le prédécesseur " + adresse(courant) + " lâche " + adresse(courant->suivant.get())
        + " et récupère " + adresse(courant->suivant->suivant.get()) + ".");
    auto retire = std::move(courant->suivant);
    courant->suivant = std::move(retire->suivant);
    --taille_;
    return std::move(retire->valeur);
}

template<typename T> T *ListeChainee<T>::en(std::size_t index)
{
    Noeud *noeud = noeudEn(index);
    return noeud ? &noeud->valeur : nullptr;
}

template<typename T> auto ListeChainee<T>::en(std::size_t index) const -> const T *
{
    const Noeud *noeud = noeudEn(index);
    return noeud ? &noeud->valeur : nullptr;
}

template<typename T> template<typename F> void ListeChainee<T>::pourChaque(F visiteur) const
{
    const Noeud *courant = tete_.get();
    std::size_t index = 0;
    while (courant != nullptr) {
        const Noeud *suivant = courant->suivant.get();
        visiteur(index, courant->valeur, static_cast<const void *>(courant),
            static_cast<const void *>(suivant));
        courant = suivant;
        ++index;
    }
}

template<typename T> typename ListeChainee<T>::Noeud *ListeChainee<T>::noeudEn(std::size_t index)
{
    if (index >= taille_) {
        return nullptr;
    }
    Noeud *courant = tete_.get();
    for (std::size_t i = 0; i < index; ++i) {
        courant = courant->suivant.get();
    }
    return courant;
}

template<typename T>
auto ListeChainee<T>::noeudEn(std::size_t index) const -> const typename ListeChainee<T>::Noeud *
{
    if (index >= taille_) {
        return nullptr;
    }
    const Noeud *courant = tete_.get();
    for (std::size_t i = 0; i < index; ++i) {
        courant = courant->suivant.get();
    }
    return courant;
}

template<typename T> void ListeChainee<T>::dire(const std::string &message)
{
    if (journal_ != nullptr) {
        journal_->pas(message);
    }
}

template<typename T> std::string ListeChainee<T>::adresse(const void *pointeur)
{
    if (pointeur == nullptr) {
        return "nul";
    }
    std::ostringstream flux;
    flux << pointeur;
    return flux.str();
}

#endif
