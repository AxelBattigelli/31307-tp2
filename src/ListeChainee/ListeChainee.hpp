/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Liste simplement chaînée
*/

#pragma once

#include "Journal/Journal.hpp"

#include <memory>
#include <optional>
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
        T valeur;
        std::unique_ptr<Noeud> suivant;

        explicit Noeud(T valeur);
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
    [[nodiscard]] bool vide() const;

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
    bool inserer(std::size_t index, T valeur);

    /**
     * @brief Retire le chaînon à un index.
     * @param index Position du chaînon à retirer.
     * @return La valeur retirée, ou nullopt si l'index est hors de la liste.
     */
    std::optional<T> retirer(std::size_t index);

    /**
     * @brief Accès à la valeur d'un index.
     * @param index Position, 0 pour la tête.
     * @return Pointeur vers la valeur, ou nullptr si l'index est hors de la liste.
     */
    T *en(std::size_t index);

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
    Noeud *noeudEn(std::size_t index);
    [[nodiscard]] auto noeudEn(std::size_t index) const -> const Noeud *;

    void dire(const std::string &message);
    static std::string adresse(const void *pointeur);

    std::unique_ptr<Noeud> tete_;       /**< Tête possédée. */
    std::size_t taille_ = 0;            /**< Nombre de chaînons. */
    JournalPasAPas *journal_ = nullptr; /**< Journal suivi, ou nullptr. */
};

#include "ListeChainee/ListeChainee.cpp"
