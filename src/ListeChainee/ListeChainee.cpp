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
    _journal = journal;
}

template<typename T> bool ListeChainee<T>::vide() const
{
    return _taille == 0;
}

template<typename T> std::size_t ListeChainee<T>::taille() const
{
    return _taille;
}

template<typename T> void ListeChainee<T>::vider()
{
    dire("On lâche la tête " + adresse(_tete.get()) + " : le reste de la chaîne part avec elle.");
    _tete.reset();
    _taille = 0;
}

template<typename T> void ListeChainee<T>::ajouterDebut(T valeur)
{
    inserer(0, std::move(valeur));
}

template<typename T> void ListeChainee<T>::ajouterFin(T valeur)
{
    inserer(_taille, std::move(valeur));
}

template<typename T> bool ListeChainee<T>::inserer(std::size_t index, T valeur)
{
    if (index > _taille) {
        dire("Index " + std::to_string(index) + " refusé : la liste n'a que "
            + std::to_string(_taille) + " chaînon(s).");
        return false;
    }

    auto nouveau = std::make_unique<Noeud>(std::move(valeur));
    dire("Nouveau chaînon alloué en " + adresse(nouveau.get()) + ", son suivant est encore nul.");

    if (index == 0) {
        dire("Insertion en tête. Le suivant du nouveau chaînon devient l'ancienne tête "
            + adresse(_tete.get()) + ".");
        nouveau->suivant = std::move(_tete);
        dire("La tête de liste pointe maintenant vers " + adresse(nouveau.get()) + ".");
        _tete = std::move(nouveau);
        ++_taille;
        return true;
    }

    Noeud *courant = _tete.get();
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
    ++_taille;
    return true;
}

template<typename T> std::optional<T> ListeChainee<T>::retirer(std::size_t index)
{
    if (index >= _taille) {
        dire("Rien à retirer à l'index " + std::to_string(index) + ".");
        return std::nullopt;
    }

    if (index == 0) {
        dire("Retrait de la tête " + adresse(_tete.get()) + ". La nouvelle tête sera "
            + adresse(_tete->suivant.get()) + ".");
        auto retire = std::move(_tete);
        _tete = std::move(retire->suivant);
        --_taille;
        return std::move(retire->valeur);
    }

    Noeud *courant = _tete.get();
    for (std::size_t i = 0; i + 1 < index; ++i) {
        dire("Avancée jusqu'au prédécesseur : " + adresse(courant) + " → "
            + adresse(courant->suivant.get()) + ".");
        courant = courant->suivant.get();
    }

    dire("Le prédécesseur " + adresse(courant) + " lâche " + adresse(courant->suivant.get())
        + " et récupère " + adresse(courant->suivant->suivant.get()) + ".");
    auto retire = std::move(courant->suivant);
    courant->suivant = std::move(retire->suivant);
    --_taille;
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
    const Noeud *courant = _tete.get();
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
    if (index >= _taille) {
        return nullptr;
    }
    Noeud *courant = _tete.get();
    for (std::size_t i = 0; i < index; ++i) {
        courant = courant->suivant.get();
    }
    return courant;
}

template<typename T>
auto ListeChainee<T>::noeudEn(std::size_t index) const -> const typename ListeChainee<T>::Noeud *
{
    if (index >= _taille) {
        return nullptr;
    }
    const Noeud *courant = _tete.get();
    for (std::size_t i = 0; i < index; ++i) {
        courant = courant->suivant.get();
    }
    return courant;
}

template<typename T> void ListeChainee<T>::dire(const std::string &message)
{
    if (_journal != nullptr) {
        _journal->pas(message);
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
