/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Liste simplement chaînée
*/

#pragma once

#include "Journal/Journal.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <utility>

/**
 * @file ListeChainee.hpp
 * @brief Liste simplement chaînée.
 */

/**
 * @class ListeChainee
 * @brief Liste simplement chaînée.
 * @tparam T Type stocké dans chaque chaînon.
 *
 * Chaque nœud appartient au précédent par un unique_ptr : détruire la
 * liste, ou un nœud du milieu, libère tout le reste de la chaîne sans
 * delete écrit à la main.
 *
 * Règle des cinq, écrite ici pour que le choix soit visible. La classe
 * ne possède rien d'autre que le unique_ptr de tête, donc les cinq
 * opérations spéciales n'ont pas de code maison : copie interdite
 * (deux listes ne doivent pas croire qu'elles possèdent les mêmes
 * nœuds), déplacement laissé au compilateur, destructeur par défaut.
 */
template<typename T> class ListeChainee {
    struct Noeud {
        explicit Noeud(T valeur);

      private:
        friend class ListeChainee;
        T _valeur;
        std::unique_ptr<Noeud> _suivant;
    };

  public:
    ListeChainee() = default;
    ListeChainee(const ListeChainee &) = delete;
    auto operator=(const ListeChainee &) -> ListeChainee & = delete;
    ListeChainee(ListeChainee &&) noexcept = default;
    auto operator=(ListeChainee &&) noexcept -> ListeChainee & = default;
    ~ListeChainee() = default;

    /**
     * @brief Branche le journal pas à pas. Un pointeur nul le débranche.
     * @param journal Journal à suivre, ou nullptr.
     */
    void suivre(JournalPasAPas *journal);

    /**
     * @brief Indique si la liste n'a aucun chaînon.
     * @return Vrai s'il n'y a pas de tête.
     */
    [[nodiscard]] auto vide() const -> bool;

    /**
     * @brief Compte les chaînons.
     * @return Le nombre de chaînons.
     */
    [[nodiscard]] std::size_t taille() const;

    /** @brief Lâche la tête. Le reste de la chaîne part avec elle. */
    void vider();

    /**
     * @brief Insère une valeur en tête.
     * @param valeur Valeur stockée dans le nouveau chaînon.
     */
    void ajouterDebut(T valeur);

    /**
     * @brief Insère une valeur en fin.
     * @param valeur Valeur stockée dans le nouveau chaînon.
     */
    void ajouterFin(T valeur);

    /**
     * @brief Insère une valeur à un index.
     * @param index Position. 0 est la tête. index == taille() ajoute à la fin.
     * @param valeur Valeur stockée dans le nouveau chaînon.
     * @return Faux si l'index est plus grand que la taille.
     */
    auto inserer(std::size_t index, T valeur) -> bool;

    /**
     * @brief Retire le chaînon à un index.
     * @param index Position du chaînon à retirer.
     * @return La valeur retirée, ou nullopt si l'index est hors de la liste.
     */
    auto retirer(std::size_t index) -> std::optional<T>;

    /**
     * @brief Accès à la valeur d'un index.
     * @param index Position, 0 pour la tête.
     * @return Pointeur vers la valeur, ou nullptr si l'index est hors de la liste.
     */
    auto en(std::size_t index) -> T *;

    /**
     * @brief Accès en lecture seule à la valeur d'un index.
     * @param index Position, 0 pour la tête.
     * @return Pointeur vers la valeur, ou nullptr si l'index est hors de la liste.
     */
    [[nodiscard]] auto en(std::size_t index) const -> const T *;

    /**
     * @brief Parcourt la liste de la tête vers la fin.
     * @tparam F Fonction f(index, valeur, adresse du nœud, adresse du suivant ou nullptr).
     * @param visiteur Fonction appelée pour chaque chaînon.
     */
    template<typename F> void pourChaque(F visiteur) const;

  private:
    auto noeudEn(std::size_t index) -> Noeud *;
    [[nodiscard]] auto noeudEn(std::size_t index) const -> const Noeud *;

    void dire(const std::string &message);
    static auto adresse(const void *pointeur) -> std::string;

    std::unique_ptr<Noeud> _tete;       /**< Tête possédée. */
    std::size_t _taille = 0;            /**< Nombre de chaînons. */
    JournalPasAPas *_journal = nullptr; /**< Journal suivi, ou nullptr. */
};

template<typename T> ListeChainee<T>::Noeud::Noeud(T valeur) : _valeur(std::move(valeur)) {}

template<typename T> void ListeChainee<T>::suivre(JournalPasAPas *journal)
{
    _journal = journal;
}

template<typename T> auto ListeChainee<T>::vide() const -> bool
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

template<typename T> auto ListeChainee<T>::inserer(std::size_t index, T valeur) -> bool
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
        nouveau->_suivant = std::move(_tete);
        dire("La tête de liste pointe maintenant vers " + adresse(nouveau.get()) + ".");
        _tete = std::move(nouveau);
        ++_taille;
        return true;
    }

    Noeud *courant = _tete.get();
    for (std::size_t i = 0; i + 1 < index; ++i) {
        dire("Avancée " + std::to_string(i) + " → " + std::to_string(i + 1) + " : de "
            + adresse(courant) + " vers " + adresse(courant->_suivant.get()) + ".");
        courant = courant->_suivant.get();
    }

    dire("On s'arrête après le chaînon " + adresse(courant) + ". Le nouveau doit pointer vers "
        + adresse(courant->_suivant.get()) + ".");
    nouveau->_suivant = std::move(courant->_suivant);
    dire("Puis " + adresse(courant) + " pointe vers le nouveau chaînon " + adresse(nouveau.get())
        + ".");
    courant->_suivant = std::move(nouveau);
    ++_taille;
    return true;
}

template<typename T> auto ListeChainee<T>::retirer(std::size_t index) -> std::optional<T>
{
    if (index >= _taille) {
        dire("Rien à retirer à l'index " + std::to_string(index) + ".");
        return std::nullopt;
    }

    if (index == 0) {
        dire("Retrait de la tête " + adresse(_tete.get()) + ". La nouvelle tête sera "
            + adresse(_tete->_suivant.get()) + ".");
        auto retire = std::move(_tete);
        _tete = std::move(retire->_suivant);
        --_taille;
        return std::move(retire->_valeur);
    }

    Noeud *courant = _tete.get();
    for (std::size_t i = 0; i + 1 < index; ++i) {
        dire("Avancée jusqu'au prédécesseur : " + adresse(courant) + " → "
            + adresse(courant->_suivant.get()) + ".");
        courant = courant->_suivant.get();
    }

    dire("Le prédécesseur " + adresse(courant) + " lâche " + adresse(courant->_suivant.get())
        + " et récupère " + adresse(courant->_suivant->_suivant.get()) + ".");
    auto retire = std::move(courant->_suivant);
    courant->_suivant = std::move(retire->_suivant);
    --_taille;
    return std::move(retire->_valeur);
}

template<typename T> auto ListeChainee<T>::en(std::size_t index) -> T *
{
    Noeud *noeud = noeudEn(index);
    return noeud ? &noeud->_valeur : nullptr;
}

template<typename T> auto ListeChainee<T>::en(std::size_t index) const -> const T *
{
    const Noeud *noeud = noeudEn(index);
    return noeud ? &noeud->_valeur : nullptr;
}

template<typename T> template<typename F> void ListeChainee<T>::pourChaque(F visiteur) const
{
    const Noeud *courant = _tete.get();
    std::size_t index = 0;
    while (courant != nullptr) {
        const Noeud *suivant = courant->_suivant.get();
        visiteur(index, courant->_valeur, static_cast<const void *>(courant),
            static_cast<const void *>(suivant));
        courant = suivant;
        ++index;
    }
}

template<typename T>
auto ListeChainee<T>::noeudEn(std::size_t index) -> typename ListeChainee<T>::Noeud *
{
    if (index >= _taille) {
        return nullptr;
    }
    Noeud *courant = _tete.get();
    for (std::size_t i = 0; i < index; ++i) {
        courant = courant->_suivant.get();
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
        courant = courant->_suivant.get();
    }
    return courant;
}

template<typename T> void ListeChainee<T>::dire(const std::string &message)
{
    if (_journal != nullptr) {
        _journal->pas(message);
    }
}

template<typename T> auto ListeChainee<T>::adresse(const void *pointeur) -> std::string
{
    if (pointeur == nullptr) {
        return "nul";
    }
    std::ostringstream flux;
    flux << pointeur;
    return flux.str();
}
