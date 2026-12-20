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
 * @class Cepage
 * @brief Un cépage du catalogue.
 *
 * Les parents sont des noms, pas des pointeurs : la généalogie est
 * reconstruite à part, dans un arbre binaire qui n'est pas l'arbre de
 * recherche. Mélanger les deux m'aurait donné un fils gauche qui
 * signifie tantôt « plus petit » tantôt « parent ».
 */
class Cepage {
  public:
    /** @brief Fiche vide, remplie ensuite par les définisseurs. */
    Cepage() = default;

    /**
     * @brief Construit une fiche complète.
     * @param nom Nom du cépage.
     * @param couleur Couleur, blanc ou rouge dans l'exemple.
     * @param parentGauche Premier parent, vide pour un ancêtre.
     * @param parentDroit Second parent, vide pour un ancêtre.
     * @param note Note libre.
     */
    Cepage(std::string nom, std::string couleur, std::string parentGauche, std::string parentDroit,
        std::string note);

    /** @brief Nom du cépage. */
    [[nodiscard]] auto nom() const -> const std::string &;
    /** @brief Couleur, blanc ou rouge dans l'exemple. */
    [[nodiscard]] auto couleur() const -> const std::string &;
    /** @brief Premier parent, vide pour un ancêtre. */
    [[nodiscard]] auto parentGauche() const -> const std::string &;
    /** @brief Second parent, vide pour un ancêtre. */
    [[nodiscard]] auto parentDroit() const -> const std::string &;
    /** @brief Note libre, souvent la source de la parenté. */
    [[nodiscard]] auto note() const -> const std::string &;

    /**
     * @brief Remplace le nom.
     * @param nom Nouveau nom.
     */
    void definirNom(std::string nom);
    /**
     * @brief Remplace la couleur.
     * @param couleur Nouvelle couleur.
     */
    void definirCouleur(std::string couleur);
    /**
     * @brief Remplace le premier parent.
     * @param parentGauche Nouveau parent gauche.
     */
    void definirParentGauche(std::string parentGauche);
    /**
     * @brief Remplace le second parent.
     * @param parentDroit Nouveau parent droit.
     */
    void definirParentDroit(std::string parentDroit);
    /**
     * @brief Remplace la note.
     * @param note Nouvelle note.
     */
    void definirNote(std::string note);

    /**
     * @brief Indique si les deux parents sont renseignés.
     * @return Vrai si parentGauche et parentDroit ne sont pas vides.
     */
    [[nodiscard]] auto aParents() const -> bool;

  private:
    std::string _nom;          /**< Nom du cépage. */
    std::string _couleur;      /**< Couleur, blanc ou rouge dans l'exemple. */
    std::string _parentGauche; /**< Premier parent, vide pour un ancêtre. */
    std::string _parentDroit;  /**< Second parent, vide pour un ancêtre. */
    std::string _note;         /**< Note libre, souvent la source de la parenté. */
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
