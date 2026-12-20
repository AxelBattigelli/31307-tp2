/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Arbre binaire quelconque et arbre de recherche
*/

#pragma once

#include "Journal/Journal.hpp"

#include <functional>
#include <memory>
#include <ostream>
#include <string>
#include <utility>

/**
 * @file ArbreBinaire.hpp
 * @brief Arbre binaire quelconque et arbre de recherche.
 */

/**
 * @class ArbreBinaire
 * @brief Arbre binaire quelconque : gauche et droite n'ont pas de sens de tri.
 * @tparam T Type stocké dans chaque nœud.
 *
 * Je m'en sers pour la généalogie, où le fils gauche est un parent et
 * non pas « une valeur plus petite ». Les nœuds appartiennent au parent
 * par un unique_ptr. Copie interdite, déplacement laissé au compilateur.
 */
template<typename T> class ArbreBinaire {
  public:
    /**
     * @struct Noeud
     * @brief Un nœud de l'arbre quelconque.
     *
     * Les champs sont publics : la généalogie attache elle-même les
     * deux parents, ce qu'un arbre de recherche ne laisserait pas faire.
     */
    struct Noeud {
        T valeur;                      /**< Valeur du nœud. */
        std::unique_ptr<Noeud> gauche; /**< Fils gauche, possédé. */
        std::unique_ptr<Noeud> droite; /**< Fils droit, possédé. */

        /**
         * @brief Construit un nœud sans fils.
         * @param valeur Valeur stockée.
         */
        explicit Noeud(T valeur);
    };

    ArbreBinaire() = default;
    ArbreBinaire(const ArbreBinaire &) = delete;
    auto operator=(const ArbreBinaire &) -> ArbreBinaire & = delete;
    ArbreBinaire(ArbreBinaire &&) noexcept = default;
    auto operator=(ArbreBinaire &&) noexcept -> ArbreBinaire & = default;
    ~ArbreBinaire() = default;

    /**
     * @brief Branche le journal pas à pas. Un pointeur nul le débranche.
     * @param journal Journal à suivre, ou nullptr.
     */
    void suivre(JournalPasAPas *journal);

    /**
     * @brief Indique si l'arbre n'a pas de racine.
     * @return Vrai si l'arbre est vide.
     */
    [[nodiscard]] bool vide() const;

    /**
     * @brief Racine, pour attacher les parents à la main.
     * @return La racine, ou nullptr si l'arbre est vide.
     */
    Noeud *racine();

    /**
     * @brief Racine en lecture seule.
     * @return La racine, ou nullptr si l'arbre est vide.
     */
    [[nodiscard]] auto racine() const -> const Noeud *;

    /**
     * @brief Crée un nœud isolé.
     * @param valeur Valeur stockée.
     * @return Le nœud, possédé par l'appelant jusqu'à l'attache.
     */
    static std::unique_ptr<Noeud> creer(T valeur);

    /**
     * @brief Remplace la racine. L'ancienne racine est détruite.
     * @param racine Nouvelle racine, ou nullptr pour vider.
     */
    void definirRacine(std::unique_ptr<Noeud> racine);

    /** @brief Détruit tout l'arbre à partir de la racine. */
    void effacer();

    /**
     * @brief Parcours préfixe : le nœud, puis gauche, puis droite.
     * @tparam F Fonction appelée avec la valeur de chaque nœud.
     * @param visiteur Fonction appelée pour chaque valeur.
     */
    template<typename F> void parcoursPrefixe(F visiteur) const;

    /**
     * @brief Parcours infixe : gauche, le nœud, puis droite.
     * @tparam F Fonction appelée avec la valeur de chaque nœud.
     * @param visiteur Fonction appelée pour chaque valeur.
     */
    template<typename F> void parcoursInfixe(F visiteur) const;

    /**
     * @brief Parcours postfixe : gauche, droite, puis le nœud.
     * @tparam F Fonction appelée avec la valeur de chaque nœud.
     * @param visiteur Fonction appelée pour chaque valeur.
     */
    template<typename F> void parcoursPostfixe(F visiteur) const;

    /**
     * @brief Compte les nœuds.
     * @return Le nombre de nœuds, 0 si l'arbre est vide.
     */
    [[nodiscard]] int taille() const;

    /**
     * @brief Hauteur de l'arbre.
     * @return 0 si l'arbre est vide, 1 pour une racine seule.
     */
    [[nodiscard]] int hauteur() const;

    /**
     * @brief Dessine l'arbre, G et D marquant le côté.
     * @param flux Flux de sortie.
     * @param libelle Fonction qui transforme une valeur en texte.
     */
    void afficher(std::ostream &flux, const std::function<std::string(const T &)> &libelle) const;

  private:
    template<typename F> void prefixe(const Noeud *n, F &visiteur) const;

    template<typename F> void infixe(const Noeud *n, F &visiteur) const;

    template<typename F> void postfixe(const Noeud *n, F &visiteur) const;

    void dessinerEnfants(std::ostream &flux, const Noeud *n, const std::string &prefixe,
        const std::function<std::string(const T &)> &libelle) const;

    void dessiner(std::ostream &flux, const Noeud *n, const std::string &prefixe, const char *cote,
        bool dernier, const std::function<std::string(const T &)> &libelle) const;

    int compter(const Noeud *n) const;
    int mesurer(const Noeud *n) const;

    void dire(const std::string &message);
    static std::string adresse(const void *pointeur);

    std::unique_ptr<Noeud> racine_;     /**< Racine possédée. */
    JournalPasAPas *journal_ = nullptr; /**< Journal suivi, ou nullptr. */
};

/**
 * @class ArbreRecherche
 * @brief Arbre binaire de recherche. L'ordre vient du comparateur.
 * @tparam T Type stocké. T doit être copiable : retirer un nœud à deux
 *         fils copie la valeur du successeur infixe avant de détacher
 *         ce successeur.
 *
 * L'ordre vient du comparateur, pas de la place des parents. Pas de
 * repli sur operator< : Cepage n'en a pas, et un repli devrait quand
 * même compiler pour tous les T.
 */
template<typename T> class ArbreRecherche {
    struct Noeud {
        T valeur;
        std::unique_ptr<Noeud> gauche;
        std::unique_ptr<Noeud> droite;

        explicit Noeud(T valeur);
    };

  public:
    ArbreRecherche() = default;
    ArbreRecherche(const ArbreRecherche &) = delete;
    auto operator=(const ArbreRecherche &) -> ArbreRecherche & = delete;
    ArbreRecherche(ArbreRecherche &&) noexcept = default;
    auto operator=(ArbreRecherche &&) noexcept -> ArbreRecherche & = default;
    ~ArbreRecherche() = default;

    /**
     * @brief Branche le journal pas à pas. Un pointeur nul le débranche.
     * @param journal Journal à suivre, ou nullptr.
     */
    void suivre(JournalPasAPas *journal);

    /**
     * @brief Fixe l'ordre de recherche.
     * @param avant Comparateur strict : vrai si premier se classe avant second.
     */
    void definirAvant(std::function<bool(const T &, const T &)> avant);

    /**
     * @brief Fixe le texte affiché pour une valeur.
     * @param libelle Fonction qui transforme une valeur en texte.
     */
    void definirLibelle(std::function<std::string(const T &)> libelle);

    /**
     * @brief Indique si l'arbre n'a pas de racine.
     * @return Vrai si l'arbre est vide.
     */
    [[nodiscard]] bool vide() const;

    /**
     * @brief Compte les nœuds.
     * @return Le nombre de nœuds, 0 si l'arbre est vide.
     */
    [[nodiscard]] int taille() const;

    /**
     * @brief Hauteur de l'arbre.
     * @return 0 si l'arbre est vide, 1 pour une racine seule.
     */
    [[nodiscard]] int hauteur() const;

    /**
     * @brief Insère une valeur en descendant à gauche ou à droite.
     * @param valeur Valeur à insérer. Un doublon est refusé.
     * @return Faux si la valeur était déjà présente.
     */
    bool inserer(T valeur);

    /**
     * @brief Cherche une valeur.
     * @param cible Valeur cherchée. Pour un Cepage, seul le nom compte.
     * @return Pointeur vers la valeur stockée, ou nullptr.
     */
    auto chercher(const T &cible) const -> const T *;

    /**
     * @brief Retire une valeur.
     * @param cible Valeur à retirer.
     * @return Faux si la valeur n'était pas dans l'arbre.
     *
     * Une feuille disparaît. Un nœud à un fils est remplacé par ce fils.
     * Un nœud à deux fils reçoit la valeur du successeur infixe.
     */
    bool retirer(const T &cible);

    /** @brief Détruit tout l'arbre à partir de la racine. */
    void effacer();

    /**
     * @brief Parcours préfixe : le nœud, puis gauche, puis droite.
     * @tparam F Fonction appelée avec la valeur de chaque nœud.
     * @param visiteur Fonction appelée pour chaque valeur.
     */
    template<typename F> void parcoursPrefixe(F visiteur) const;

    /**
     * @brief Parcours infixe : gauche, le nœud, puis droite.
     * @tparam F Fonction appelée avec la valeur de chaque nœud.
     * @param visiteur Fonction appelée pour chaque valeur.
     *
     * Sur un arbre de recherche, cet ordre suit les clés.
     */
    template<typename F> void parcoursInfixe(F visiteur) const;

    /**
     * @brief Parcours postfixe : gauche, droite, puis le nœud.
     * @tparam F Fonction appelée avec la valeur de chaque nœud.
     * @param visiteur Fonction appelée pour chaque valeur.
     */
    template<typename F> void parcoursPostfixe(F visiteur) const;

    /**
     * @brief Dessine l'arbre, G et D marquant le côté.
     * @param flux Flux de sortie.
     */
    void afficher(std::ostream &flux) const;

    /**
     * @brief Tableau des liens, pour voir les adresses et pas seulement le dessin.
     * @param flux Flux de sortie.
     */
    void afficherLiens(std::ostream &flux) const;

  private:
    // Pas de repli sur operator< : Cepage n'en a pas, et un repli
    // devrait quand même compiler pour tous les T.
    bool avant(const T &premier, const T &second) const;
    std::string etiquette(const T &valeur) const;

    bool insererLien(std::unique_ptr<Noeud> &lien, Noeud *parent, T valeur);

    // Le successeur infixe d'un nœud à deux fils est le plus à gauche
    // de son sous-arbre droit. On copie sa valeur, puis on raccorde
    // son éventuel fils droit à la place qu'il occupait.
    std::unique_ptr<Noeud> retirerDepuis(
        std::unique_ptr<Noeud> noeud, const T &cible, bool &retire);

    template<typename F> void prefixe(const Noeud *n, F &visiteur) const;

    template<typename F> void infixe(const Noeud *n, F &visiteur) const;

    template<typename F> void postfixe(const Noeud *n, F &visiteur) const;

    void dessinerEnfants(std::ostream &flux, const Noeud *n, const std::string &prefixe) const;
    void dessiner(std::ostream &flux, const Noeud *n, const std::string &prefixe, const char *cote,
        bool dernier) const;

    void liens(std::ostream &flux, const Noeud *n) const;
    static std::string completer(const std::string &texte, std::size_t largeur);

    int compter(const Noeud *n) const;
    int mesurer(const Noeud *n) const;

    void dire(const std::string &message);
    static std::string adresse(const void *pointeur);

    std::unique_ptr<Noeud> racine_;                   /**< Racine possédée. */
    JournalPasAPas *journal_ = nullptr;               /**< Journal suivi, ou nullptr. */
    std::function<bool(const T &, const T &)> avant_; /**< Ordre de recherche. */
    std::function<std::string(const T &)> libelle_;   /**< Texte affiché pour une valeur. */
};

#include "ArbreBinaire/ArbreBinaire.cpp"
