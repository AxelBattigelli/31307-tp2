/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation des arbres binaire et de recherche
*/

#ifndef ARBRE_BINAIRE_CPP
#define ARBRE_BINAIRE_CPP

#include "ArbreBinaire/ArbreBinaire.hpp"

#include "Journal/Journal.hpp"
#include "Texte/Texte.hpp"

#include <cstddef>
#include <functional>
#include <ostream>
#include <sstream>
#include <string>

/**
 * @file ArbreBinaire.cpp
 * @brief Implémentation des arbres binaire et de recherche.
 *
 * Ce fichier est inclus par ArbreBinaire.hpp : les classes sont des
 * modèles, le compilateur a besoin du corps des fonctions.
 */

template<typename T> ArbreBinaire<T>::Noeud::Noeud(T valeur) : valeur(std::move(valeur)) {}

template<typename T> void ArbreBinaire<T>::suivre(JournalPasAPas *journal)
{
    journal_ = journal;
}

template<typename T> bool ArbreBinaire<T>::vide() const
{
    return racine_ == nullptr;
}

template<typename T> typename ArbreBinaire<T>::Noeud *ArbreBinaire<T>::racine()
{
    return racine_.get();
}

template<typename T>
auto ArbreBinaire<T>::racine() const -> const typename ArbreBinaire<T>::Noeud *
{
    return racine_.get();
}

template<typename T>
std::unique_ptr<typename ArbreBinaire<T>::Noeud> ArbreBinaire<T>::creer(T valeur)
{
    return std::make_unique<Noeud>(std::move(valeur));
}

template<typename T> void ArbreBinaire<T>::definirRacine(std::unique_ptr<Noeud> racine)
{
    dire("La racine passe de " + adresse(racine_.get()) + " à " + adresse(racine.get()) + ".");
    racine_ = std::move(racine);
}

template<typename T> void ArbreBinaire<T>::effacer()
{
    dire("Effacement de l'arbre, racine " + adresse(racine_.get()) + ".");
    racine_.reset();
}

template<typename T> template<typename F> void ArbreBinaire<T>::parcoursPrefixe(F visiteur) const
{
    prefixe(racine_.get(), visiteur);
}

template<typename T> template<typename F> void ArbreBinaire<T>::parcoursInfixe(F visiteur) const
{
    infixe(racine_.get(), visiteur);
}

template<typename T> template<typename F> void ArbreBinaire<T>::parcoursPostfixe(F visiteur) const
{
    postfixe(racine_.get(), visiteur);
}

template<typename T> int ArbreBinaire<T>::taille() const
{
    return compter(racine_.get());
}

template<typename T> int ArbreBinaire<T>::hauteur() const
{
    return mesurer(racine_.get());
}

template<typename T>
void ArbreBinaire<T>::afficher(
    std::ostream &flux, const std::function<std::string(const T &)> &libelle) const
{
    if (!racine_) {
        flux << "(arbre vide)\n";
        return;
    }
    flux << libelle(racine_->valeur) << "\n";
    dessinerEnfants(flux, racine_.get(), "", libelle);
}

template<typename T>
template<typename F>
void ArbreBinaire<T>::prefixe(const Noeud *n, F &visiteur) const
{
    if (n == nullptr) {
        return;
    }
    visiteur(n->valeur);
    prefixe(n->gauche.get(), visiteur);
    prefixe(n->droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreBinaire<T>::infixe(const Noeud *n, F &visiteur) const
{
    if (n == nullptr) {
        return;
    }
    infixe(n->gauche.get(), visiteur);
    visiteur(n->valeur);
    infixe(n->droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreBinaire<T>::postfixe(const Noeud *n, F &visiteur) const
{
    if (n == nullptr) {
        return;
    }
    postfixe(n->gauche.get(), visiteur);
    postfixe(n->droite.get(), visiteur);
    visiteur(n->valeur);
}

template<typename T>
void ArbreBinaire<T>::dessinerEnfants(std::ostream &flux, const Noeud *n,
    const std::string &prefixe, const std::function<std::string(const T &)> &libelle) const
{
    if (n->gauche) {
        dessiner(flux, n->gauche.get(), prefixe, "G", n->droite == nullptr, libelle);
    }
    if (n->droite) {
        dessiner(flux, n->droite.get(), prefixe, "D", true, libelle);
    }
}

template<typename T>
void ArbreBinaire<T>::dessiner(std::ostream &flux, const Noeud *n, const std::string &prefixe,
    const char *cote, bool dernier, const std::function<std::string(const T &)> &libelle) const
{
    flux << prefixe << (dernier ? "└── " : "├── ") << cote << " " << libelle(n->valeur) << "\n";
    const std::string suite = prefixe + (dernier ? "    " : "│   ");
    dessinerEnfants(flux, n, suite, libelle);
}

template<typename T> int ArbreBinaire<T>::compter(const Noeud *n) const
{
    if (n == nullptr) {
        return 0;
    }
    return 1 + compter(n->gauche.get()) + compter(n->droite.get());
}

template<typename T> int ArbreBinaire<T>::mesurer(const Noeud *n) const
{
    if (n == nullptr) {
        return 0;
    }
    const int hauteurGauche = mesurer(n->gauche.get());
    const int hauteurDroite = mesurer(n->droite.get());
    return 1 + (hauteurGauche > hauteurDroite ? hauteurGauche : hauteurDroite);
}

template<typename T> void ArbreBinaire<T>::dire(const std::string &message)
{
    if (journal_ != nullptr) {
        journal_->pas(message);
    }
}

template<typename T> std::string ArbreBinaire<T>::adresse(const void *pointeur)
{
    if (pointeur == nullptr) {
        return "nul";
    }
    std::ostringstream flux;
    flux << pointeur;
    return flux.str();
}

template<typename T> ArbreRecherche<T>::Noeud::Noeud(T valeur) : valeur(std::move(valeur)) {}

template<typename T> void ArbreRecherche<T>::suivre(JournalPasAPas *journal)
{
    journal_ = journal;
}

template<typename T>
void ArbreRecherche<T>::definirAvant(std::function<bool(const T &, const T &)> avant)
{
    avant_ = std::move(avant);
}

template<typename T>
void ArbreRecherche<T>::definirLibelle(std::function<std::string(const T &)> libelle)
{
    libelle_ = std::move(libelle);
}

template<typename T> bool ArbreRecherche<T>::vide() const
{
    return racine_ == nullptr;
}

template<typename T> int ArbreRecherche<T>::taille() const
{
    return compter(racine_.get());
}

template<typename T> int ArbreRecherche<T>::hauteur() const
{
    return mesurer(racine_.get());
}

template<typename T> bool ArbreRecherche<T>::inserer(T valeur)
{
    return insererLien(racine_, nullptr, std::move(valeur));
}

template<typename T> const T *ArbreRecherche<T>::chercher(const T &cible) const
{
    const Noeud *courant = racine_.get();
    while (courant != nullptr) {
        if (avant(cible, courant->valeur)) {
            courant = courant->gauche.get();
        } else if (avant(courant->valeur, cible)) {
            courant = courant->droite.get();
        } else {
            return &courant->valeur;
        }
    }
    return nullptr;
}

template<typename T> bool ArbreRecherche<T>::retirer(const T &cible)
{
    bool retire = false;
    racine_ = retirerDepuis(std::move(racine_), cible, retire);
    return retire;
}

template<typename T> void ArbreRecherche<T>::effacer()
{
    racine_.reset();
}

template<typename T> template<typename F> void ArbreRecherche<T>::parcoursPrefixe(F visiteur) const
{
    prefixe(racine_.get(), visiteur);
}

template<typename T> template<typename F> void ArbreRecherche<T>::parcoursInfixe(F visiteur) const
{
    infixe(racine_.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::parcoursPostfixe(F visiteur) const
{
    postfixe(racine_.get(), visiteur);
}

template<typename T> void ArbreRecherche<T>::afficher(std::ostream &flux) const
{
    if (!racine_) {
        flux << "(arbre vide)\n";
        return;
    }
    flux << etiquette(racine_->valeur) << "\n";
    dessinerEnfants(flux, racine_.get(), "");
}

template<typename T> void ArbreRecherche<T>::afficherLiens(std::ostream &flux) const
{
    if (!racine_) {
        flux << "(arbre vide)\n";
        return;
    }
    flux << "nœud              contenu                           gauche            droite\n";
    liens(flux, racine_.get());
}

template<typename T> bool ArbreRecherche<T>::avant(const T &premier, const T &second) const
{
    return avant_(premier, second);
}

template<typename T> std::string ArbreRecherche<T>::etiquette(const T &valeur) const
{
    if (libelle_) {
        return libelle_(valeur);
    }
    return "(élément)";
}

template<typename T>
bool ArbreRecherche<T>::insererLien(std::unique_ptr<Noeud> &lien, Noeud *parent, T valeur)
{
    if (!lien) {
        lien = std::make_unique<Noeud>(std::move(valeur));
        if (parent == nullptr) {
            dire("L'arbre est vide. " + adresse(lien.get()) + " (« " + etiquette(lien->valeur)
                + " ») devient la racine.");
        } else {
            const char *cote = parent->gauche.get() == lien.get() ? "gauche" : "droit";
            dire("Le fils " + std::string(cote) + " de " + adresse(parent) + " (« "
                + etiquette(parent->valeur) + " ») reçoit le nœud " + adresse(lien.get()) + " (« "
                + etiquette(lien->valeur) + " »).");
        }
        return true;
    }

    if (!avant(valeur, lien->valeur) && !avant(lien->valeur, valeur)) {
        dire("« " + etiquette(valeur) + " » est déjà présent en " + adresse(lien.get())
            + ". On ne crée pas de doublon.");
        return false;
    }

    if (avant(valeur, lien->valeur)) {
        dire("« " + etiquette(valeur) + " » est avant « " + etiquette(lien->valeur)
            + " » : descente à gauche de " + adresse(lien.get()) + ".");
        return insererLien(lien->gauche, lien.get(), std::move(valeur));
    }

    dire("« " + etiquette(valeur) + " » est après « " + etiquette(lien->valeur)
        + " » : descente à droite de " + adresse(lien.get()) + ".");
    return insererLien(lien->droite, lien.get(), std::move(valeur));
}

template<typename T>
std::unique_ptr<typename ArbreRecherche<T>::Noeud> ArbreRecherche<T>::retirerDepuis(
    std::unique_ptr<Noeud> noeud, const T &cible, bool &retire)
{
    if (!noeud) {
        dire("On arrive sur un lien nul : « " + etiquette(cible) + " » n'est pas dans l'arbre.");
        retire = false;
        return nullptr;
    }

    if (avant(cible, noeud->valeur)) {
        dire("« " + etiquette(cible) + " » est avant « " + etiquette(noeud->valeur)
            + " » : on continue à gauche de " + adresse(noeud.get()) + ".");
        noeud->gauche = retirerDepuis(std::move(noeud->gauche), cible, retire);
        return noeud;
    }
    if (avant(noeud->valeur, cible)) {
        dire("« " + etiquette(cible) + " » est après « " + etiquette(noeud->valeur)
            + " » : on continue à droite de " + adresse(noeud.get()) + ".");
        noeud->droite = retirerDepuis(std::move(noeud->droite), cible, retire);
        return noeud;
    }

    retire = true;
    dire("Nœud trouvé : " + adresse(noeud.get()) + " (« " + etiquette(noeud->valeur) + " »).");

    if (!noeud->gauche && !noeud->droite) {
        dire("Feuille : le lien qui menait ici devient nul.");
        return nullptr;
    }
    if (!noeud->gauche) {
        dire("Pas de fils gauche. Le fils droit " + adresse(noeud->droite.get())
            + " prend la place.");
        return std::move(noeud->droite);
    }
    if (!noeud->droite) {
        dire("Pas de fils droit. Le fils gauche " + adresse(noeud->gauche.get())
            + " prend la place.");
        return std::move(noeud->gauche);
    }

    dire("Deux fils. On cherche le successeur infixe dans le sous-arbre droit "
        + adresse(noeud->droite.get()) + ".");
    Noeud *parentSucc = noeud.get();
    Noeud *succ = noeud->droite.get();
    while (succ->gauche) {
        dire("Le nœud " + adresse(succ) + " (« " + etiquette(succ->valeur)
            + " ») a un fils gauche : on descend encore.");
        parentSucc = succ;
        succ = succ->gauche.get();
    }
    dire("Successeur : " + adresse(succ) + " (« " + etiquette(succ->valeur)
        + " »). Sa valeur remplace celle du nœud retiré, puis on le détache.");

    if (parentSucc == noeud.get()) {
        T conservee = succ->valeur;
        auto reste = std::move(noeud->droite->droite);
        noeud->valeur = std::move(conservee);
        noeud->droite = std::move(reste);
    } else {
        T conservee = succ->valeur;
        auto reste = std::move(parentSucc->gauche->droite);
        noeud->valeur = std::move(conservee);
        parentSucc->gauche = std::move(reste);
    }
    return noeud;
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::prefixe(const Noeud *n, F &visiteur) const
{
    if (n == nullptr) {
        return;
    }
    visiteur(n->valeur);
    prefixe(n->gauche.get(), visiteur);
    prefixe(n->droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::infixe(const Noeud *n, F &visiteur) const
{
    if (n == nullptr) {
        return;
    }
    infixe(n->gauche.get(), visiteur);
    visiteur(n->valeur);
    infixe(n->droite.get(), visiteur);
}

template<typename T>
template<typename F>
void ArbreRecherche<T>::postfixe(const Noeud *n, F &visiteur) const
{
    if (n == nullptr) {
        return;
    }
    postfixe(n->gauche.get(), visiteur);
    postfixe(n->droite.get(), visiteur);
    visiteur(n->valeur);
}

template<typename T>
void ArbreRecherche<T>::dessinerEnfants(
    std::ostream &flux, const Noeud *n, const std::string &prefixe) const
{
    if (n->gauche) {
        dessiner(flux, n->gauche.get(), prefixe, "G", n->droite == nullptr);
    }
    if (n->droite) {
        dessiner(flux, n->droite.get(), prefixe, "D", true);
    }
}

template<typename T>
void ArbreRecherche<T>::dessiner(std::ostream &flux, const Noeud *n, const std::string &prefixe,
    const char *cote, bool dernier) const
{
    flux << prefixe << (dernier ? "└── " : "├── ") << cote << " " << etiquette(n->valeur) << "\n";
    const std::string suite = prefixe + (dernier ? "    " : "│   ");
    dessinerEnfants(flux, n, suite);
}

template<typename T> void ArbreRecherche<T>::liens(std::ostream &flux, const Noeud *n) const
{
    if (n == nullptr) {
        return;
    }
    flux << completer(adresse(n), 16) << "  " << completer(etiquette(n->valeur), 32) << "  "
         << completer(adresse(n->gauche.get()), 16) << "  " << adresse(n->droite.get()) << "\n";
    liens(flux, n->gauche.get());
    liens(flux, n->droite.get());
}

template<typename T>
std::string ArbreRecherche<T>::completer(const std::string &texte, std::size_t largeur)
{
    const std::size_t largeurTexte = largeurAffichee(texte);
    if (largeurTexte >= largeur) {
        return texte;
    }
    return texte + std::string(largeur - largeurTexte, ' ');
}

template<typename T> int ArbreRecherche<T>::compter(const Noeud *n) const
{
    if (n == nullptr) {
        return 0;
    }
    return 1 + compter(n->gauche.get()) + compter(n->droite.get());
}

template<typename T> int ArbreRecherche<T>::mesurer(const Noeud *n) const
{
    if (n == nullptr) {
        return 0;
    }
    const int hauteurGauche = mesurer(n->gauche.get());
    const int hauteurDroite = mesurer(n->droite.get());
    return 1 + (hauteurGauche > hauteurDroite ? hauteurGauche : hauteurDroite);
}

template<typename T> void ArbreRecherche<T>::dire(const std::string &message)
{
    if (journal_ != nullptr) {
        journal_->pas(message);
    }
}

template<typename T> std::string ArbreRecherche<T>::adresse(const void *pointeur)
{
    if (pointeur == nullptr) {
        return "nul";
    }
    std::ostringstream flux;
    flux << pointeur;
    return flux.str();
}

#endif
