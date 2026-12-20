/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Arbre binaire quelconque et arbre de recherche
*/

#pragma once

#include "Journal/Journal.hpp"
#include "Texte/Texte.hpp"

#include <cstddef>
#include <functional>
#include <memory>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>

/**
 * @file ArbreBinaire.hpp
 * @brief Arbre binaire quelconque et arbre de recherche.
 *
 * Les classes sont des modèles : le compilateur a besoin du corps des
 * fonctions, donc les définitions sont dans ce fichier.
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
     * @class Noeud
     * @brief Un nœud de l'arbre quelconque.
     *
     * La généalogie attache elle-même les deux parents, ce qu'un arbre
     * de recherche ne laisserait pas faire. Les champs restent privés :
     * on lit la valeur et les fils, et on attache un fils par un
     * définisseur.
     */
    class Noeud {
      public:
        /**
         * @brief Construit un nœud sans fils.
         * @param valeur Valeur stockée.
         */
        explicit Noeud(T valeur);

        /** @brief Valeur du nœud. */
        [[nodiscard]] auto valeur() const -> const T &;
        /** @brief Fils gauche, ou nullptr. */
        auto gauche() -> Noeud *;
        /** @brief Fils gauche en lecture seule, ou nullptr. */
        [[nodiscard]] auto gauche() const -> const Noeud *;
        /** @brief Fils droit, ou nullptr. */
        auto droite() -> Noeud *;
        /** @brief Fils droit en lecture seule, ou nullptr. */
        [[nodiscard]] auto droite() const -> const Noeud *;

        /**
         * @brief Remplace le fils gauche. L'ancien fils est détruit.
         * @param fils Nouveau fils, ou nullptr.
         */
        void definirGauche(std::unique_ptr<Noeud> fils);
        /**
         * @brief Remplace le fils droit. L'ancien fils est détruit.
         * @param fils Nouveau fils, ou nullptr.
         */
        void definirDroite(std::unique_ptr<Noeud> fils);

      private:
        friend class ArbreBinaire;
        T _valeur;                      /**< Valeur du nœud. */
        std::unique_ptr<Noeud> _gauche; /**< Fils gauche, possédé. */
        std::unique_ptr<Noeud> _droite; /**< Fils droit, possédé. */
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
    [[nodiscard]] auto vide() const -> bool;

    /**
     * @brief Racine, pour attacher les parents à la main.
     * @return La racine, ou nullptr si l'arbre est vide.
     */
    auto racine() -> Noeud *;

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
    static auto creer(T valeur) -> std::unique_ptr<Noeud>;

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
    [[nodiscard]] auto taille() const -> int;

    /**
     * @brief Hauteur de l'arbre.
     * @return 0 si l'arbre est vide, 1 pour une racine seule.
     */
    [[nodiscard]] auto hauteur() const -> int;

    /**
     * @brief Dessine l'arbre, G et D marquant le côté.
     * @param flux Flux de sortie.
     * @param libelle Fonction qui transforme une valeur en texte.
     */
    void afficher(std::ostream &flux, const std::function<std::string(const T &)> &libelle) const;

  private:
    template<typename F> void prefixe(const Noeud *noeud, F &visiteur) const;

    template<typename F> void infixe(const Noeud *noeud, F &visiteur) const;

    template<typename F> void postfixe(const Noeud *noeud, F &visiteur) const;

    void dessinerEnfants(std::ostream &flux, const Noeud *noeud, const std::string &prefixe,
        const std::function<std::string(const T &)> &libelle) const;

    void dessiner(std::ostream &flux, const Noeud *noeud, const std::string &prefixe,
        const char *cote, bool dernier,
        const std::function<std::string(const T &)> &libelle) const;

    auto compter(const Noeud *noeud) const -> int;
    auto mesurer(const Noeud *noeud) const -> int;

    void dire(const std::string &message);
    static auto adresse(const void *pointeur) -> std::string;

    std::unique_ptr<Noeud> _racine;     /**< Racine possédée. */
    JournalPasAPas *_journal = nullptr; /**< Journal suivi, ou nullptr. */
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
    class Noeud {
      public:
        explicit Noeud(T valeur);

      private:
        friend class ArbreRecherche;
        T _valeur;
        std::unique_ptr<Noeud> _gauche;
        std::unique_ptr<Noeud> _droite;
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
    [[nodiscard]] auto vide() const -> bool;

    /**
     * @brief Compte les nœuds.
     * @return Le nombre de nœuds, 0 si l'arbre est vide.
     */
    [[nodiscard]] auto taille() const -> int;

    /**
     * @brief Hauteur de l'arbre.
     * @return 0 si l'arbre est vide, 1 pour une racine seule.
     */
    [[nodiscard]] auto hauteur() const -> int;

    /**
     * @brief Insère une valeur en descendant à gauche ou à droite.
     * @param valeur Valeur à insérer. Un doublon est refusé.
     * @return Faux si la valeur était déjà présente.
     */
    auto inserer(T valeur) -> bool;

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
    auto retirer(const T &cible) -> bool;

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
    auto avant(const T &premier, const T &second) const -> bool;
    auto etiquette(const T &valeur) const -> std::string;

    auto insererLien(std::unique_ptr<Noeud> &lien, Noeud *parent, T valeur) -> bool;

    // Le successeur infixe d'un nœud à deux fils est le plus à gauche
    // de son sous-arbre droit. On copie sa valeur, puis on raccorde
    // son éventuel fils droit à la place qu'il occupait.
    auto retirerDepuis(std::unique_ptr<Noeud> noeud, const T &cible, bool &retire)
        -> std::unique_ptr<Noeud>;

    template<typename F> void prefixe(const Noeud *noeud, F &visiteur) const;

    template<typename F> void infixe(const Noeud *noeud, F &visiteur) const;

    template<typename F> void postfixe(const Noeud *noeud, F &visiteur) const;

    void dessinerEnfants(std::ostream &flux, const Noeud *noeud, const std::string &prefixe) const;
    void dessiner(std::ostream &flux, const Noeud *noeud, const std::string &prefixe,
        const char *cote, bool dernier) const;

    void liens(std::ostream &flux, const Noeud *noeud) const;
    static auto completer(const std::string &texte, std::size_t largeur) -> std::string;

    auto compter(const Noeud *noeud) const -> int;
    auto mesurer(const Noeud *noeud) const -> int;

    void dire(const std::string &message);
    static auto adresse(const void *pointeur) -> std::string;

    std::unique_ptr<Noeud> _racine;                   /**< Racine possédée. */
    JournalPasAPas *_journal = nullptr;               /**< Journal suivi, ou nullptr. */
    std::function<bool(const T &, const T &)> _avant; /**< Ordre de recherche. */
    std::function<std::string(const T &)> _libelle;   /**< Texte affiché pour une valeur. */
};

template<typename T> ArbreBinaire<T>::Noeud::Noeud(T valeur) : _valeur(std::move(valeur)) {}

template<typename T> auto ArbreBinaire<T>::Noeud::valeur() const -> const T &
{
    return _valeur;
}

template<typename T> auto ArbreBinaire<T>::Noeud::gauche() -> Noeud *
{
    return _gauche.get();
}

template<typename T> auto ArbreBinaire<T>::Noeud::gauche() const -> const Noeud *
{
    return _gauche.get();
}

template<typename T> auto ArbreBinaire<T>::Noeud::droite() -> Noeud *
{
    return _droite.get();
}

template<typename T> auto ArbreBinaire<T>::Noeud::droite() const -> const Noeud *
{
    return _droite.get();
}

template<typename T> void ArbreBinaire<T>::Noeud::definirGauche(std::unique_ptr<Noeud> fils)
{
    _gauche = std::move(fils);
}

template<typename T> void ArbreBinaire<T>::Noeud::definirDroite(std::unique_ptr<Noeud> fils)
{
    _droite = std::move(fils);
}

template<typename T> void ArbreBinaire<T>::suivre(JournalPasAPas *journal)
{
    _journal = journal;
}

template<typename T> auto ArbreBinaire<T>::vide() const -> bool
{
    return _racine == nullptr;
}

template<typename T> auto ArbreBinaire<T>::racine() -> Noeud *
{
    return _racine.get();
}

template<typename T> auto ArbreBinaire<T>::racine() const -> const Noeud *
{
    return _racine.get();
}

template<typename T> auto ArbreBinaire<T>::creer(T valeur) -> std::unique_ptr<Noeud>
{
    return std::make_unique<Noeud>(std::move(valeur));
}

template<typename T> void ArbreBinaire<T>::definirRacine(std::unique_ptr<Noeud> racine)
{
    dire("La racine passe de " + adresse(_racine.get()) + " à " + adresse(racine.get()) + ".");
    _racine = std::move(racine);
}

template<typename T> void ArbreBinaire<T>::effacer()
{
    dire("Effacement de l'arbre, racine " + adresse(_racine.get()) + ".");
    _racine.reset();
}

template<typename T> template<typename F> void ArbreBinaire<T>::parcoursPrefixe(F visiteur) const
{
    prefixe(_racine.get(), visiteur);
}

template<typename T> template<typename F> void ArbreBinaire<T>::parcoursInfixe(F visiteur) const
{
    infixe(_racine.get(), visiteur);
}

template<typename T> template<typename F> void ArbreBinaire<T>::parcoursPostfixe(F visiteur) const
{
    postfixe(_racine.get(), visiteur);
}

template<typename T> auto ArbreBinaire<T>::taille() const -> int
{
    return compter(_racine.get());
}

template<typename T> auto ArbreBinaire<T>::hauteur() const -> int
{
    return mesurer(_racine.get());
}

template<typename T>
void ArbreBinaire<T>::afficher(
    std::ostream &flux, const std::function<std::string(const T &)> &libelle) const
{
    if (!_racine) {
        flux << "(arbre vide)\n";
        return;
    }
    flux << libelle(_racine->_valeur) << "\n";
    dessinerEnfants(flux, _racine.get(), "", libelle);
}

template<typename T>
template<typename F>
void ArbreBinaire<T>::prefixe(const Noeud *noeud, F &visiteur) const
{
    if (noeud == nullptr) {
        return;
    }
    visiteur(noeud->_valeur);
    prefixe(noeud->_gauche.get(), visiteur);
    prefixe(noeud->_droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreBinaire<T>::infixe(const Noeud *noeud, F &visiteur) const
{
    if (noeud == nullptr) {
        return;
    }
    infixe(noeud->_gauche.get(), visiteur);
    visiteur(noeud->_valeur);
    infixe(noeud->_droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreBinaire<T>::postfixe(const Noeud *noeud, F &visiteur) const
{
    if (noeud == nullptr) {
        return;
    }
    postfixe(noeud->_gauche.get(), visiteur);
    postfixe(noeud->_droite.get(), visiteur);
    visiteur(noeud->_valeur);
}

template<typename T>
void ArbreBinaire<T>::dessinerEnfants(std::ostream &flux, const Noeud *noeud,
    const std::string &prefixe, const std::function<std::string(const T &)> &libelle) const
{
    if (noeud->_gauche) {
        dessiner(flux, noeud->_gauche.get(), prefixe, "G", noeud->_droite == nullptr, libelle);
    }
    if (noeud->_droite) {
        dessiner(flux, noeud->_droite.get(), prefixe, "D", true, libelle);
    }
}

template<typename T>
void ArbreBinaire<T>::dessiner(std::ostream &flux, const Noeud *noeud, const std::string &prefixe,
    const char *cote, bool dernier, const std::function<std::string(const T &)> &libelle) const
{
    flux << prefixe << (dernier ? "└── " : "├── ") << cote << " " << libelle(noeud->_valeur)
         << "\n";
    const std::string suite = prefixe + (dernier ? "    " : "│   ");
    dessinerEnfants(flux, noeud, suite, libelle);
}

template<typename T> auto ArbreBinaire<T>::compter(const Noeud *noeud) const -> int
{
    if (noeud == nullptr) {
        return 0;
    }
    return 1 + compter(noeud->_gauche.get()) + compter(noeud->_droite.get());
}

template<typename T> auto ArbreBinaire<T>::mesurer(const Noeud *noeud) const -> int
{
    if (noeud == nullptr) {
        return 0;
    }
    const int hauteurGauche = mesurer(noeud->_gauche.get());
    const int hauteurDroite = mesurer(noeud->_droite.get());
    return 1 + (hauteurGauche > hauteurDroite ? hauteurGauche : hauteurDroite);
}

template<typename T> void ArbreBinaire<T>::dire(const std::string &message)
{
    if (_journal != nullptr) {
        _journal->pas(message);
    }
}

template<typename T> auto ArbreBinaire<T>::adresse(const void *pointeur) -> std::string
{
    if (pointeur == nullptr) {
        return "nul";
    }
    std::ostringstream flux;
    flux << pointeur;
    return flux.str();
}

template<typename T> ArbreRecherche<T>::Noeud::Noeud(T valeur) : _valeur(std::move(valeur)) {}

template<typename T> void ArbreRecherche<T>::suivre(JournalPasAPas *journal)
{
    _journal = journal;
}

template<typename T>
void ArbreRecherche<T>::definirAvant(std::function<bool(const T &, const T &)> avant)
{
    _avant = std::move(avant);
}

template<typename T>
void ArbreRecherche<T>::definirLibelle(std::function<std::string(const T &)> libelle)
{
    _libelle = std::move(libelle);
}

template<typename T> auto ArbreRecherche<T>::vide() const -> bool
{
    return _racine == nullptr;
}

template<typename T> auto ArbreRecherche<T>::taille() const -> int
{
    return compter(_racine.get());
}

template<typename T> auto ArbreRecherche<T>::hauteur() const -> int
{
    return mesurer(_racine.get());
}

template<typename T> auto ArbreRecherche<T>::inserer(T valeur) -> bool
{
    return insererLien(_racine, nullptr, std::move(valeur));
}

template<typename T> auto ArbreRecherche<T>::chercher(const T &cible) const -> const T *
{
    const Noeud *courant = _racine.get();
    while (courant != nullptr) {
        if (avant(cible, courant->_valeur)) {
            courant = courant->_gauche.get();
        } else if (avant(courant->_valeur, cible)) {
            courant = courant->_droite.get();
        } else {
            return &courant->_valeur;
        }
    }
    return nullptr;
}

template<typename T> auto ArbreRecherche<T>::retirer(const T &cible) -> bool
{
    bool retire = false;
    _racine = retirerDepuis(std::move(_racine), cible, retire);
    return retire;
}

template<typename T> void ArbreRecherche<T>::effacer()
{
    _racine.reset();
}

template<typename T> template<typename F> void ArbreRecherche<T>::parcoursPrefixe(F visiteur) const
{
    prefixe(_racine.get(), visiteur);
}

template<typename T> template<typename F> void ArbreRecherche<T>::parcoursInfixe(F visiteur) const
{
    infixe(_racine.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::parcoursPostfixe(F visiteur) const
{
    postfixe(_racine.get(), visiteur);
}

template<typename T> void ArbreRecherche<T>::afficher(std::ostream &flux) const
{
    if (!_racine) {
        flux << "(arbre vide)\n";
        return;
    }
    flux << etiquette(_racine->_valeur) << "\n";
    dessinerEnfants(flux, _racine.get(), "");
}

template<typename T> void ArbreRecherche<T>::afficherLiens(std::ostream &flux) const
{
    if (!_racine) {
        flux << "(arbre vide)\n";
        return;
    }
    flux << "nœud              contenu                           gauche            droite\n";
    liens(flux, _racine.get());
}

template<typename T> auto ArbreRecherche<T>::avant(const T &premier, const T &second) const -> bool
{
    return _avant(premier, second);
}

template<typename T> auto ArbreRecherche<T>::etiquette(const T &valeur) const -> std::string
{
    if (_libelle) {
        return _libelle(valeur);
    }
    return "(élément)";
}

template<typename T>
auto ArbreRecherche<T>::insererLien(std::unique_ptr<Noeud> &lien, Noeud *parent, T valeur) -> bool
{
    if (!lien) {
        lien = std::make_unique<Noeud>(std::move(valeur));
        if (parent == nullptr) {
            dire("L'arbre est vide. " + adresse(lien.get()) + " (« " + etiquette(lien->_valeur)
                + " ») devient la racine.");
        } else {
            const char *cote = parent->_gauche.get() == lien.get() ? "gauche" : "droit";
            dire("Le fils " + std::string(cote) + " de " + adresse(parent) + " (« "
                + etiquette(parent->_valeur) + " ») reçoit le nœud " + adresse(lien.get()) + " (« "
                + etiquette(lien->_valeur) + " »).");
        }
        return true;
    }

    if (!avant(valeur, lien->_valeur) && !avant(lien->_valeur, valeur)) {
        dire("« " + etiquette(valeur) + " » est déjà présent en " + adresse(lien.get())
            + ". On ne crée pas de doublon.");
        return false;
    }

    if (avant(valeur, lien->_valeur)) {
        dire("« " + etiquette(valeur) + " » est avant « " + etiquette(lien->_valeur)
            + " » : descente à gauche de " + adresse(lien.get()) + ".");
        return insererLien(lien->_gauche, lien.get(), std::move(valeur));
    }

    dire("« " + etiquette(valeur) + " » est après « " + etiquette(lien->_valeur)
        + " » : descente à droite de " + adresse(lien.get()) + ".");
    return insererLien(lien->_droite, lien.get(), std::move(valeur));
}

template<typename T>
auto ArbreRecherche<T>::retirerDepuis(std::unique_ptr<Noeud> noeud, const T &cible, bool &retire)
    -> std::unique_ptr<Noeud>
{
    if (!noeud) {
        dire("On arrive sur un lien nul : « " + etiquette(cible) + " » n'est pas dans l'arbre.");
        retire = false;
        return nullptr;
    }

    if (avant(cible, noeud->_valeur)) {
        dire("« " + etiquette(cible) + " » est avant « " + etiquette(noeud->_valeur)
            + " » : on continue à gauche de " + adresse(noeud.get()) + ".");
        noeud->_gauche = retirerDepuis(std::move(noeud->_gauche), cible, retire);
        return noeud;
    }
    if (avant(noeud->_valeur, cible)) {
        dire("« " + etiquette(cible) + " » est après « " + etiquette(noeud->_valeur)
            + " » : on continue à droite de " + adresse(noeud.get()) + ".");
        noeud->_droite = retirerDepuis(std::move(noeud->_droite), cible, retire);
        return noeud;
    }

    retire = true;
    dire("Nœud trouvé : " + adresse(noeud.get()) + " (« " + etiquette(noeud->_valeur) + " »).");

    if (!noeud->_gauche && !noeud->_droite) {
        dire("Feuille : le lien qui menait ici devient nul.");
        return nullptr;
    }
    if (!noeud->_gauche) {
        dire("Pas de fils gauche. Le fils droit " + adresse(noeud->_droite.get())
            + " prend la place.");
        return std::move(noeud->_droite);
    }
    if (!noeud->_droite) {
        dire("Pas de fils droit. Le fils gauche " + adresse(noeud->_gauche.get())
            + " prend la place.");
        return std::move(noeud->_gauche);
    }

    dire("Deux fils. On cherche le successeur infixe dans le sous-arbre droit "
        + adresse(noeud->_droite.get()) + ".");
    Noeud *parentSucc = noeud.get();
    Noeud *succ = noeud->_droite.get();
    while (succ->_gauche) {
        dire("Le nœud " + adresse(succ) + " (« " + etiquette(succ->_valeur)
            + " ») a un fils gauche : on descend encore.");
        parentSucc = succ;
        succ = succ->_gauche.get();
    }
    dire("Successeur : " + adresse(succ) + " (« " + etiquette(succ->_valeur)
        + " »). Sa valeur remplace celle du nœud retiré, puis on le détache.");

    if (parentSucc == noeud.get()) {
        T conservee = succ->_valeur;
        auto reste = std::move(noeud->_droite->_droite);
        noeud->_valeur = std::move(conservee);
        noeud->_droite = std::move(reste);
    } else {
        T conservee = succ->_valeur;
        auto reste = std::move(parentSucc->_gauche->_droite);
        noeud->_valeur = std::move(conservee);
        parentSucc->_gauche = std::move(reste);
    }
    return noeud;
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::prefixe(const Noeud *noeud, F &visiteur) const
{
    if (noeud == nullptr) {
        return;
    }
    visiteur(noeud->_valeur);
    prefixe(noeud->_gauche.get(), visiteur);
    prefixe(noeud->_droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::infixe(const Noeud *noeud, F &visiteur) const
{
    if (noeud == nullptr) {
        return;
    }
    infixe(noeud->_gauche.get(), visiteur);
    visiteur(noeud->_valeur);
    infixe(noeud->_droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::postfixe(const Noeud *noeud, F &visiteur) const
{
    if (noeud == nullptr) {
        return;
    }
    postfixe(noeud->_gauche.get(), visiteur);
    postfixe(noeud->_droite.get(), visiteur);
    visiteur(noeud->_valeur);
}

template<typename T>
void ArbreRecherche<T>::dessinerEnfants(
    std::ostream &flux, const Noeud *noeud, const std::string &prefixe) const
{
    if (noeud->_gauche) {
        dessiner(flux, noeud->_gauche.get(), prefixe, "G", noeud->_droite == nullptr);
    }
    if (noeud->_droite) {
        dessiner(flux, noeud->_droite.get(), prefixe, "D", true);
    }
}

template<typename T>
void ArbreRecherche<T>::dessiner(std::ostream &flux, const Noeud *noeud,
    const std::string &prefixe, const char *cote, bool dernier) const
{
    flux << prefixe << (dernier ? "└── " : "├── ") << cote << " " << etiquette(noeud->_valeur)
         << "\n";
    const std::string suite = prefixe + (dernier ? "    " : "│   ");
    dessinerEnfants(flux, noeud, suite);
}

template<typename T> void ArbreRecherche<T>::liens(std::ostream &flux, const Noeud *noeud) const
{
    if (noeud == nullptr) {
        return;
    }
    flux << completer(adresse(noeud), 16) << "  " << completer(etiquette(noeud->_valeur), 32)
         << "  " << completer(adresse(noeud->_gauche.get()), 16) << "  "
         << adresse(noeud->_droite.get()) << "\n";
    liens(flux, noeud->_gauche.get());
    liens(flux, noeud->_droite.get());
}

template<typename T>
auto ArbreRecherche<T>::completer(const std::string &texte, std::size_t largeur) -> std::string
{
    const std::size_t largeurTexte = largeurAffichee(texte);
    if (largeurTexte >= largeur) {
        return texte;
    }
    return texte + std::string(largeur - largeurTexte, ' ');
}

template<typename T> auto ArbreRecherche<T>::compter(const Noeud *noeud) const -> int
{
    if (noeud == nullptr) {
        return 0;
    }
    return 1 + compter(noeud->_gauche.get()) + compter(noeud->_droite.get());
}

template<typename T> auto ArbreRecherche<T>::mesurer(const Noeud *noeud) const -> int
{
    if (noeud == nullptr) {
        return 0;
    }
    const int hauteurGauche = mesurer(noeud->_gauche.get());
    const int hauteurDroite = mesurer(noeud->_droite.get());
    return 1 + (hauteurGauche > hauteurDroite ? hauteurGauche : hauteurDroite);
}

template<typename T> void ArbreRecherche<T>::dire(const std::string &message)
{
    if (_journal != nullptr) {
        _journal->pas(message);
    }
}

template<typename T> auto ArbreRecherche<T>::adresse(const void *pointeur) -> std::string
{
    if (pointeur == nullptr) {
        return "nul";
    }
    std::ostringstream flux;
    flux << pointeur;
    return flux.str();
}
