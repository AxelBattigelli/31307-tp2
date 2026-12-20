/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Menu, exemple du domaine et contrôles internes
*/

#include "Application/Application.hpp"

#include "ArbreBinaire/ArbreBinaire.hpp"
#include "Cepage/Cepage.hpp"
#include "Journal/Journal.hpp"
#include "ListeChainee/ListeChainee.hpp"
#include "Produits/Produits.hpp"
#include "Texte/Texte.hpp"

#include <array>
#include <cstddef>
#include <cstdio>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
    #include <io.h>
#else
    #include <unistd.h>
#endif

/**
 * @file Application.cpp
 * @brief Menu, exemple du domaine et contrôles internes.
 *
 * Domaine des Deux Ceps.
 *
 * La volée de dégustation est une liste chaînée : l'ordre des verres
 * compte, et on glisse une bouteille entre deux autres sans tout
 * décaler comme dans un tableau.
 *
 * Le catalogue est un arbre binaire de recherche sur le nom.
 * La généalogie est un autre arbre binaire, sans ordre de tri :
 * gauche et droite y sont les deux parents d'un croisement.
 */

namespace
{

    const int ANNEE = 2026; /**< Année de référence pour la garde. */

    /**
     * @brief Indique si l'entrée standard est un terminal.
     * @return Vrai si la saisie vient d'un terminal.
     */
    auto entreeInteractive() -> bool
    {
#ifdef _WIN32
        return _isatty(_fileno(stdin)) != 0;
#else
        return isatty(STDIN_FILENO) != 0;
#endif
    }

    /**
     * @struct Fiche
     * @brief Ligne de l'exemple, avant de devenir un Cepage.
     */
    struct Fiche {
        const char *nom;          /**< Nom du cépage. */
        const char *couleur;      /**< Couleur. */
        const char *parentGauche; /**< Premier parent, vide pour un ancêtre. */
        const char *parentDroit;  /**< Second parent, vide pour un ancêtre. */
        const char *note;         /**< Note affichée sur la fiche. */
    };

    // L'ordre d'insertion n'est pas alphabétique. Insérer déjà trié
    // aurait fait dégénérer l'arbre de recherche en liste. Je place
    // d'abord les noms du milieu pour que l'exemple reste lisible.
    const std::array<Fiche, 15> FICHES = {{
        {
            "Madeleine royale",
            "blanc",
            "Pinot noir",
            "Trollinger",
            "Parents proposés par Vouillamoz et Arnold : Pinot x Schiava grossa (Trollinger).",
        },
        {
            "Chardonnay",
            "blanc",
            "Pinot noir",
            "Gouais blanc",
            "Parenté établie par Bowers et al. (1999).",
        },
        {
            "Pinot noir",
            "rouge",
            "",
            "",
            "Ancêtre. Pinot gris et Pinot blanc sont des mutants, pas des croisements, donc ils "
            "n'ont pas deux parents.",
        },
        {"Cabernet franc", "rouge", "", "", "Parent du Cabernet Sauvignon et du Merlot."},
        {
            "Gamay",
            "rouge",
            "Pinot noir",
            "Gouais blanc",
            "Même couple de parents que le Chardonnay.",
        },
        {
            "Merlot",
            "rouge",
            "Cabernet franc",
            "Magdeleine noire des Charentes",
            "Parenté établie par Boursiquot et al. (2009).",
        },
        {"Sauvignon blanc", "blanc", "", "", "Parent du Cabernet Sauvignon."},
        {
            "Aligoté",
            "blanc",
            "Pinot noir",
            "Gouais blanc",
            "Même couple de parents que le Chardonnay.",
        },
        {
            "Cabernet Sauvignon",
            "rouge",
            "Cabernet franc",
            "Sauvignon blanc",
            "Parenté établie par Bowers et Meredith (1997).",
        },
        {
            "Chenin blanc",
            "blanc",
            "",
            "",
            "Sert au Coteaux du Layon de la cave. Ses parents historiques restent trop discutés "
            "pour être codés.",
        },
        {"Gouais blanc", "blanc", "", "", "Ancêtre de beaucoup de cépages de l'est de la France."},
        {
            "Magdeleine noire des Charentes",
            "rouge",
            "",
            "",
            "Second parent du Merlot. Le nom ressemble à Madeleine royale, ce n'est pas le même "
            "cépage.",
        },
        {
            "Müller-Thurgau",
            "blanc",
            "Riesling",
            "Madeleine royale",
            "Parenté établie par Dettweiler, Jung, Zyprian et Töpfer (2000).",
        },
        {
            "Riesling",
            "blanc",
            "",
            "",
            "Parent du Müller-Thurgau. Le Gouais blanc en est un parent, le second reste discuté "
            ": je ne l'invente pas.",
        },
        {
            "Trollinger",
            "rouge",
            "",
            "",
            "Aussi appelé Schiava grossa. Parent de la Madeleine royale.",
        },
    }};

    auto verifierStructures() -> int;

    /**
     * @brief Transforme une ligne de l'exemple en fiche de catalogue.
     * @param fiche Ligne constante.
     * @return Le cépage correspondant.
     */
    auto depuisFiche(const Fiche &fiche) -> Cepage
    {
        return {fiche.nom, fiche.couleur, fiche.parentGauche, fiche.parentDroit, fiche.note};
    }

    /**
     * @class Domaine
     * @brief État de la séance : catalogue, généalogie, cave et journal.
     *
     * Le catalogue cherche un cépage par le nom. La généalogie reconstruit
     * les parents. La cave garde l'ordre des verres. Les bouteilles sont
     * des shared_ptr vers Produit, pour que le polymorphisme reste visible.
     */
    class Domaine {
      public:
        /** @brief Branche le journal sur les trois structures. */
        Domaine()
        {
            _catalogue.suivre(&_journal);
            _catalogue.definirAvant(cepageAvant);
            _catalogue.definirLibelle(
                [](const Cepage &cepage) -> std::string { return cepage.nom(); });
            _cave.suivre(&_journal);
            _genealogie.suivre(&_journal);
        }

        /**
         * @brief Vide les structures et recharge les 15 cépages et 4 bouteilles.
         *
         * Le journal est coupé le temps du chargement, puis remis comme
         * l'utilisateur l'avait laissé.
         */
        void chargerExemple()
        {
            SilenceJournal const silence(_journal);
            _catalogue.effacer();
            _cave.vider();
            _genealogie.effacer();
            _prochainCode = 1;

            for (const Fiche &fiche : FICHES) {
                _catalogue.inserer(depuisFiche(fiche));
            }

            // L'ordre de la liste est l'ordre des verres, pas l'ordre d'achat.
            _cave.ajouterFin(
                std::make_shared<VinEffervescent>("Blanc de blancs", codeSuivant(), 64.0, 12.5,
                    750, 2018, 12, "Chardonnay", "Champagne", "blanc", 6.0, "traditionnelle"));
            _cave.ajouterFin(std::make_shared<Vin>("Chablis Grand Cru Les Clos", codeSuivant(),
                86.0, 13.0, 750, 2022, 15, "Chardonnay", "Chablis Grand Cru", "blanc"));
            _cave.ajouterFin(std::make_shared<Vin>("Pomerol", codeSuivant(), 72.0, 14.0, 750, 2019,
                20, "Merlot", "Pomerol", "rouge"));
            _cave.ajouterFin(std::make_shared<VinMoelleux>("Coteaux du Layon", codeSuivant(), 44.0,
                12.0, 750, 1990, 30, "Chenin blanc", "Coteaux du Layon", "blanc", 92));
        }

        /** @brief Affiche le bandeau d'ouverture. */
        void annoncer() const
        {
            bandeau("Domaine des Deux Ceps");
            std::cout << "Cave et généalogie des cépages. Exemple chargé : " << _catalogue.taille()
                      << " cépages, " << _cave.taille() << " bouteilles.\n";
            std::cout << "Le journal pas à pas est fermé. Le choix 5 l'ouvre avant une insertion\n"
                         "ou une suppression, pour voir les liens bouger un par un.\n";
        }

        /**
         * @brief Boucle du menu principal.
         * @return 0 à la sortie, y compris si l'entrée se ferme.
         */
        auto boucle() -> int
        {
            for (;;) {
                afficherMenu();
                int choix = 0;
                if (!lireChoix(choix)) {
                    return 0;
                }
                switch (choix) {
                    case 1:
                        menuCatalogue();
                        break;
                    case 2:
                        menuGenealogie();
                        break;
                    case 3:
                        menuCave();
                        break;
                    case 4:
                        deguster();
                        break;
                    case 5:
                        _journal.basculer();
                        std::cout << "Journal pas à pas : "
                                  << (_journal.actif() ? "ouvert" : "fermé") << ".\n";
                        break;
                    case 6:
                        if (confirmerRechargement()) {
                            chargerExemple();
                            std::cout << "Exemple rechargé.\n";
                        }
                        break;
                    case 0:
                        std::cout << "Fin de la séance.\n";
                        return 0;
                    default:
                        std::cout << "Ce choix n'est pas au menu.\n";
                        break;
                }
            }
        }

        /**
         * @brief Lance les contrôles internes, sans menu.
         * @return 0 si tout passe, 1 sinon.
         */
        [[nodiscard]] auto verifier() const -> int
        {
            int echecs = verifierStructures();
            echecs += verifierDomaine();
            if (echecs == 0) {
                std::cout << "Vérification interne : ok\n";
                return 0;
            }
            std::cerr << echecs << " vérification(s) en échec.\n";
            return 1;
        }

      private:
        /** @brief Affiche le menu principal et l'état du journal. */
        void afficherMenu() const
        {
            std::cout << "\n";
            separateur();
            std::cout << "Domaine des Deux Ceps\n";
            std::cout << "Journal pas à pas : " << (_journal.actif() ? "ouvert" : "fermé") << "\n";
            separateur();
            std::cout << "1  Catalogue (arbre binaire de recherche)\n";
            std::cout << "2  Généalogie (arbre binaire)\n";
            std::cout << "3  Cave (liste chaînée)\n";
            std::cout << "4  Dégustation, verre par verre\n";
            std::cout << "5  Ouvrir ou fermer le journal pas à pas\n";
            std::cout << "6  Recharger l'exemple du domaine\n";
            std::cout << "0  Quitter\n";
        }

        /** @brief Sous-menu du catalogue, arbre de recherche. */
        void menuCatalogue()
        {
            for (;;) {
                std::cout << "\nCatalogue : " << _catalogue.taille() << " cépages, hauteur "
                          << _catalogue.hauteur() << "\n";
                std::cout << "1  Forme de l'arbre\n";
                std::cout << "2  Liens entre les nœuds\n";
                std::cout << "3  Parcours infixe (ordre des noms)\n";
                std::cout << "4  Parcours préfixe\n";
                std::cout << "5  Parcours postfixe\n";
                std::cout << "6  Chercher un cépage\n";
                std::cout << "7  Ajouter un cépage\n";
                std::cout << "8  Supprimer un cépage\n";
                std::cout << "0  Retour\n";
                int choix = 0;
                if (!lireChoix(choix)) {
                    return;
                }
                switch (choix) {
                    case 1:
                        std::cout << "\n";
                        _catalogue.afficher(std::cout);
                        break;
                    case 2:
                        std::cout << "\n";
                        _catalogue.afficherLiens(std::cout);
                        break;
                    case 3:
                        afficherParcours("infixe", 3);
                        break;
                    case 4:
                        afficherParcours("préfixe", 4);
                        break;
                    case 5:
                        afficherParcours("postfixe", 5);
                        break;
                    case 6:
                        chercherCepage();
                        break;
                    case 7:
                        ajouterCepage();
                        break;
                    case 8:
                        supprimerCepage();
                        break;
                    case 0:
                        return;
                    default:
                        std::cout << "Ce choix n'est pas au menu.\n";
                        break;
                }
            }
        }

        /**
         * @brief Affiche un parcours du catalogue.
         * @param nom Nom affiché, infixe, préfixe ou postfixe.
         * @param lequel 3 pour l'infixe, 4 pour le préfixe, 5 pour le postfixe.
         */
        void afficherParcours(const char *nom, int lequel) const
        {
            std::cout << "\nParcours " << nom;
            if (lequel == 3) {
                std::cout << ". Sur un arbre de recherche, l'infixe suit l'ordre des clés.\n";
            } else {
                std::cout << ". Cet ordre n'est pas l'ordre alphabétique : il suit la forme de "
                             "l'arbre.\n";
            }
            int numero = 1;
            auto const ecrire = [&](const Cepage &cepage) -> void {
                std::cout << numero << ". " << cepage.nom();
                if (cepage.aParents()) {
                    std::cout << "  (" << cepage.parentGauche() << " × " << cepage.parentDroit()
                              << ")";
                } else {
                    std::cout << "  (ancêtre)";
                }
                std::cout << "\n";
                ++numero;
            };
            if (lequel == 3) {
                _catalogue.parcoursInfixe(ecrire);
            } else if (lequel == 4) {
                _catalogue.parcoursPrefixe(ecrire);
            } else {
                _catalogue.parcoursPostfixe(ecrire);
            }
        }

        /** @brief Cherche un cépage par le nom, accents ignorés. */
        void chercherCepage()
        {
            std::string nom;
            if (!lireObligatoire("Nom du cépage : ", nom)) {
                return;
            }
            const Cepage *cepage = _catalogue.chercher(sondeCepage(nom));
            if (cepage == nullptr) {
                std::cout << "« " << nom << " » n'est pas dans le catalogue.\n";
                return;
            }
            decrireCepage(*cepage);
        }

        /**
         * @brief Affiche la fiche d'un cépage.
         * @param cepage Fiche trouvée dans le catalogue.
         */
        static void decrireCepage(const Cepage &cepage)
        {
            std::cout << cepage.nom() << " (" << cepage.couleur() << ")\n";
            if (cepage.aParents()) {
                std::cout << "  parents  " << cepage.parentGauche() << " × "
                          << cepage.parentDroit() << "\n";
            } else {
                std::cout << "  parents  aucun (ancêtre, ou croisement non retenu)\n";
            }
            std::cout << "  note     " << cepage.note() << "\n";
        }

        /** @brief Saisit un cépage et l'insère dans le catalogue. */
        void ajouterCepage()
        {
            Cepage cepage;
            std::string nom;
            if (!lireObligatoire("Nom : ", nom)) {
                return;
            }
            cepage.definirNom(nom);
            if (_catalogue.chercher(sondeCepage(cepage.nom())) != nullptr) {
                std::cout << "Ce cépage est déjà au catalogue.\n";
                return;
            }
            std::string couleur;
            if (!lireLigne("Couleur (blanc, rouge, rosé) : ", couleur)) {
                return;
            }
            if (couleur.empty()) {
                couleur = "non précisée";
            }
            cepage.definirCouleur(couleur);
            std::string parentGauche;
            if (!lireLigne("Parent gauche (vide si ancêtre) : ", parentGauche)) {
                return;
            }
            std::string parentDroit;
            if (!lireLigne("Parent droit (vide si ancêtre) : ", parentDroit)) {
                return;
            }
            cepage.definirParentGauche(parentGauche);
            cepage.definirParentDroit(parentDroit);
            if (cepage.parentGauche().empty() != cepage.parentDroit().empty()) {
                std::cout << "Un croisement a deux parents, un ancêtre n'en a aucun. Rien n'a été "
                             "ajouté.\n";
                return;
            }
            if ((cepage.aParents())
                && (_catalogue.chercher(sondeCepage(cepage.parentGauche())) == nullptr
                    || _catalogue.chercher(sondeCepage(cepage.parentDroit())) == nullptr)) {
                std::cout << "Les deux parents doivent déjà être au catalogue, sinon la "
                             "généalogie casse.\n";
                return;
            }

            std::string note;
            if (!lireLigne("Note (facultative) : ", note)) {
                return;
            }
            cepage.definirNote(note);
            _journal.operation("Insertion dans le catalogue : " + cepage.nom());
            if (_catalogue.inserer(std::move(cepage))) {
                if (_journal.actif()) {
                    std::cout << "\n";
                }
                std::cout << "Cépage ajouté.\n";
            }
        }

        /** @brief Retire un cépage du catalogue. */
        void supprimerCepage()
        {
            std::string nom;
            if (!lireObligatoire("Nom à retirer : ", nom)) {
                return;
            }
            _journal.operation("Suppression dans le catalogue : " + nom);
            if (!_catalogue.retirer(sondeCepage(nom))) {
                std::cout << "« " << nom << " » n'est pas dans le catalogue.\n";
                return;
            }
            if (_journal.actif()) {
                std::cout << "\n";
            }
            std::cout << "Cépage retiré. Les bouteilles déjà en cave gardent le nom écrit sur "
                         "l'étiquette.\n";
        }

        /** @brief Sous-menu de la généalogie, arbre binaire sans tri. */
        void menuGenealogie()
        {
            for (;;) {
                std::cout << "\nGénéalogie\n";
                std::cout
                    << "Gauche et droite sont les deux parents, pas un ordre alphabétique.\n";
                std::cout << "1  Construire l'arbre d'un cépage\n";
                std::cout << "2  Réafficher le dernier arbre\n";
                std::cout << "0  Retour\n";
                int choix = 0;
                if (!lireChoix(choix)) {
                    return;
                }
                if (choix == 0) {
                    return;
                }
                if (choix == 2) {
                    afficherGenealogie();
                    continue;
                }
                if (choix != 1) {
                    std::cout << "Ce choix n'est pas au menu.\n";
                    continue;
                }
                std::string nom;
                if (!lireObligatoire("Cépage : ", nom)) {
                    return;
                }
                if (_catalogue.chercher(sondeCepage(nom)) == nullptr) {
                    std::cout << "« " << nom << " » n'est pas dans le catalogue.\n";
                    continue;
                }
                _journal.operation("Construction de la généalogie : " + nom);
                construireGenealogie(nom);
                afficherGenealogie();
            }
        }

        /**
         * @brief Construit l'arbre des parents d'un cépage.
         * @param nom Cépage placé à la racine.
         */
        void construireGenealogie(const std::string &nom)
        {
            _genealogie.definirRacine(ArbreBinaire<std::string>::creer(nom));
            completer(*_genealogie.racine(), 6);
        }

        /**
         * @brief Attache les deux parents, puis continue sur chaque parent.
         * @param noeud Nœud dont on cherche la fiche.
         * @param reste Profondeur encore autorisée. 0 arrête la descente.
         *
         * La descente est une pile explicite : gauche d'abord, puis droite,
         * comme l'ancien parcours récursif.
         */
        void completer(ArbreBinaire<std::string>::Noeud &noeud, int reste)
        {
            std::vector<std::pair<ArbreBinaire<std::string>::Noeud *, int>> pile;
            pile.emplace_back(&noeud, reste);
            while (!pile.empty()) {
                ArbreBinaire<std::string>::Noeud *courant = pile.back().first;
                const int profondeur = pile.back().second;
                pile.pop_back();

                const Cepage *cepage = _catalogue.chercher(sondeCepage(courant->valeur()));
                if (cepage == nullptr) {
                    _journal.pas("« " + courant->valeur() + " » n'a pas de fiche : feuille.");
                    continue;
                }
                if (!cepage->aParents() || profondeur == 0) {
                    _journal.pas("« " + cepage->nom() + " » est une feuille.");
                    continue;
                }
                _journal.pas("« " + cepage->nom() + " » reçoit deux fils : G "
                    + cepage->parentGauche() + ", D " + cepage->parentDroit() + ".");
                courant->definirGauche(ArbreBinaire<std::string>::creer(cepage->parentGauche()));
                courant->definirDroite(ArbreBinaire<std::string>::creer(cepage->parentDroit()));
                pile.emplace_back(courant->droite(), profondeur - 1);
                pile.emplace_back(courant->gauche(), profondeur - 1);
            }
        }

        /** @brief Affiche la forme, la taille, la hauteur et les trois parcours. */
        void afficherGenealogie() const
        {
            std::cout << "\nForme\n";
            _genealogie.afficher(
                std::cout, [](const std::string &nom) -> std::string { return nom; });
            if (_genealogie.vide()) {
                return;
            }
            std::cout << "Taille " << _genealogie.taille() << ", hauteur " << _genealogie.hauteur()
                      << ".\n";
            ecrireParcoursGene("préfixe (le cépage, puis ses parents)", true, false, false);
            ecrireParcoursGene("infixe", false, true, false);
            ecrireParcoursGene("postfixe (les parents avant le croisement)", false, false, true);
        }

        /**
         * @brief Écrit un parcours de la généalogie sur une ligne.
         * @param titre Texte placé avant la liste.
         * @param pre Vrai pour le parcours préfixe.
         * @param infixe Vrai pour le parcours infixe.
         * @param post Vrai pour le parcours postfixe.
         */
        void ecrireParcoursGene(const char *titre, bool pre, bool infixe, bool post) const
        {
            std::cout << titre << " : ";
            bool premier = true;
            auto const ecrire = [&](const std::string &nom) -> void {
                if (!premier) {
                    std::cout << ", ";
                }
                premier = false;
                std::cout << nom;
            };
            if (pre) {
                _genealogie.parcoursPrefixe(ecrire);
            } else if (infixe) {
                _genealogie.parcoursInfixe(ecrire);
            } else if (post) {
                _genealogie.parcoursPostfixe(ecrire);
            }
            std::cout << "\n";
        }

        /** @brief Sous-menu de la cave, liste chaînée. */
        void menuCave()
        {
            for (;;) {
                std::cout << "\nCave : " << _cave.taille() << " bouteille(s), ordre de service\n";
                std::cout << "1  Afficher la chaîne\n";
                std::cout << "2  Ajouter une bouteille\n";
                std::cout << "3  Retirer une bouteille\n";
                std::cout << "4  Héritage virtuel et polymorphisme\n";
                std::cout << "0  Retour\n";
                int choix = 0;
                if (!lireChoix(choix)) {
                    return;
                }
                switch (choix) {
                    case 1:
                        afficherCave();
                        break;
                    case 2:
                        ajouterBouteille();
                        break;
                    case 3:
                        retirerBouteille();
                        break;
                    case 4:
                        montrerConcepts();
                        break;
                    case 0:
                        return;
                    default:
                        std::cout << "Ce choix n'est pas au menu.\n";
                        break;
                }
            }
        }

        /** @brief Affiche chaque chaînon, son suivant, et l'adresse de la bouteille. */
        void afficherCave() const
        {
            if (_cave.vide()) {
                std::cout << "La cave est vide.\n";
                return;
            }
            std::cout << "\n";
            _cave.pourChaque([](std::size_t index, const std::shared_ptr<Produit> &vin,
                                 const void *noeud, const void *suivant) -> void {
                std::cout << index << "  " << vin->nom() << "  [" << vin->nomClasse() << "]\n";
                std::cout << "    chaînon " << noeud << "  suivant -> ";
                if (suivant == nullptr) {
                    std::cout << "nul";
                } else {
                    std::cout << suivant;
                }
                std::cout << "  objet " << vin.get() << "\n";
            });
        }

        /** @brief Saisit une bouteille et l'insère à l'index choisi. */
        void ajouterBouteille()
        {
            std::cout << "Type de vin\n";
            std::cout << "1  Tranquille\n2  Effervescent\n3  Moelleux\n0  Annuler\n";
            int type = 0;
            if (!lireChoix(type)) {
                return;
            }
            if (type == 0) {
                return;
            }
            if (type < 1 || type > 3) {
                std::cout << "Type inconnu.\n";
                return;
            }

            std::string nom;
            std::string cepage;
            std::string appellation;
            std::string robe;
            int annee = 0;
            int volume = 0;
            int garde = 0;
            double degre = 0;
            double prix = 0;
            if (!lireObligatoire("Nom commercial : ", nom) || !lireObligatoire("Cépage : ", cepage)
                || !lireObligatoire("Appellation : ", appellation)
                || !lireObligatoire("Robe (blanc ou rouge) : ", robe)
                || !lireEntierBorne("Millésime : ", 1900, ANNEE, annee)
                || !lireDoubleBorne("Alcool (%) : ", 0.0, 22.0, degre)
                || !lireEntierBorne("Volume (ml) : ", 1, 18000, volume)
                || !lireDoubleBorne("Prix : ", 0.0, 100000.0, prix)
                || !lireEntierBorne("Garde (années) : ", 0, 100, garde)) {
                return;
            }
            if (_catalogue.chercher(sondeCepage(cepage)) == nullptr) {
                std::cout
                    << "Ce cépage n'est pas au catalogue. La bouteille peut quand même entrer.\n";
            }

            std::shared_ptr<Produit> bouteille;
            if (type == 1) {
                bouteille = std::make_shared<Vin>(nom, codeSuivant(), prix, degre, volume, annee,
                    garde, cepage, appellation, robe);
            } else if (type == 2) {
                double pression = 0;
                std::string methode;
                if (!lireDoubleBorne("Pression (bar) : ", 0.0, 12.0, pression)
                    || !lireObligatoire("Méthode : ", methode)) {
                    return;
                }
                bouteille = std::make_shared<VinEffervescent>(nom, codeSuivant(), prix, degre,
                    volume, annee, garde, cepage, appellation, robe, pression, methode);
            } else {
                int sucre = 0;
                if (!lireEntierBorne("Sucre résiduel (g/L) : ", 0, 400, sucre)) {
                    return;
                }
                bouteille = std::make_shared<VinMoelleux>(nom, codeSuivant(), prix, degre, volume,
                    annee, garde, cepage, appellation, robe, sucre);
            }

            int index = static_cast<int>(_cave.taille());
            if (!lireIndexOuFin("Index d'insertion (vide = fin, 0 = tête) : ", index)) {
                return;
            }
            _journal.operation("Insertion dans la cave : " + bouteille->nom());
            if (_cave.inserer(static_cast<std::size_t>(index), std::move(bouteille))) {
                if (_journal.actif()) {
                    std::cout << "\n";
                }
                std::cout << "Bouteille ajoutée à l'index " << index << ".\n";
            }
        }

        /** @brief Retire la bouteille à l'index choisi. */
        void retirerBouteille()
        {
            if (_cave.vide()) {
                std::cout << "La cave est vide.\n";
                return;
            }
            afficherCave();
            int index = 0;
            if (!lireEntierBorne(
                    "Index à retirer : ", 0, static_cast<int>(_cave.taille()) - 1, index)) {
                return;
            }
            _journal.operation("Retrait dans la cave, index " + std::to_string(index));
            auto retire = _cave.retirer(static_cast<std::size_t>(index));
            if (retire) {
                std::cout << "Bouteille retirée : " << (*retire)->nom() << ".\n";
            }
        }

        /**
         * @brief Montre le polymorphisme et l'adresse unique de Produit.
         *
         * L'appel passe par une référence Produit&. Les deux chemins
         * Boisson et Perissable doivent donner la même adresse.
         */
        void montrerConcepts()
        {
            if (_cave.vide()) {
                std::cout << "La cave est vide.\n";
                return;
            }
            afficherCave();
            int index = 0;
            if (!lireEntierBorne(
                    "Index de la bouteille : ", 0, static_cast<int>(_cave.taille()) - 1, index)) {
                return;
            }
            const std::shared_ptr<Produit> &tenu = *_cave.en(static_cast<std::size_t>(index));
            const Produit &produit = *tenu;
            std::cout << "\nAppel par une référence Produit& : la classe réelle répond.\n";
            std::cout << "Classe   " << produit.nomClasse() << "\n";
            std::cout << "Famille  " << produit.famille() << "\n";
            produit.decrire(std::cout);
            std::cout << "Service  " << produit.conseilService() << "\n";

            const auto *vin = dynamic_cast<const Vin *>(&produit);
            if (vin == nullptr) {
                return;
            }
            const Produit *parBoisson = static_cast<const Boisson *>(vin);
            const Produit *parPerissable = static_cast<const Perissable *>(vin);
            std::cout << "Adresse de Produit en passant par Boisson    : " << parBoisson << "\n";
            std::cout << "Adresse de Produit en passant par Perissable : " << parPerissable
                      << "\n";
            if (parBoisson == parPerissable) {
                std::cout << "Une seule sous-partie Produit. L'héritage virtuel évite le doublon "
                             "du diamant.\n";
            } else {
                std::cout
                    << "Deux sous-parties Produit : l'héritage virtuel n'est pas en place.\n";
            }
        }

        /**
         * @brief Sert les verres dans l'ordre de la liste.
         *
         * Chaque fiche passe par un weak_ptr : le curseur de dégustation
         * ne garde pas la bouteille en vie si elle quitte la cave.
         */
        void deguster()
        {
            if (_cave.vide()) {
                std::cout << "Rien à servir.\n";
                return;
            }
            std::cout << "\nLes verres sont servis dans l'ordre de la liste.\n";
            std::cout << "Chaque fiche passe par un weak_ptr : le curseur de dégustation\n";
            std::cout << "ne garde pas la bouteille en vie si elle quitte la cave.\n";
            const int total = static_cast<int>(_cave.taille());
            for (int i = 0; i < total; ++i) {
                const std::shared_ptr<Produit> *tenu = _cave.en(static_cast<std::size_t>(i));
                if (tenu == nullptr) {
                    break;
                }
                std::weak_ptr<Produit> const verre = *tenu;
                std::cout << "\n";
                separateur();
                if (auto const vivant = verre.lock()) {
                    servir(*vivant, i + 1, total);
                } else {
                    std::cout << "Le verre " << (i + 1) << " ne pointe plus vers une bouteille.\n";
                }
                if (entreeInteractive() && i + 1 < total) {
                    std::string suite;
                    if (!lireLigne("Entrée pour le verre suivant, q pour quitter : ", suite)) {
                        return;
                    }
                    if (suite == "q" || suite == "Q") {
                        return;
                    }
                }
            }
        }

        /**
         * @brief Affiche un verre, par polymorphisme sur Produit.
         * @param produit Bouteille encore vivante.
         * @param numero Rang du verre, à partir de 1.
         * @param total Nombre de verres de la volée.
         */
        static void servir(const Produit &produit, int numero, int total)
        {
            std::cout << "Verre " << numero << " sur " << total << "\n";
            std::cout << "Classe   " << produit.nomClasse() << "\n";
            std::cout << "Famille  " << produit.famille() << "\n";
            produit.decrire(std::cout);
            if (const auto *peri = dynamic_cast<const Perissable *>(&produit)) {
                if (peri->horsGarde(ANNEE)) {
                    std::cout << "Garde    dépassée en " << ANNEE << "\n";
                } else {
                    std::cout << "Garde    encore bonne en " << ANNEE << "\n";
                }
            }
            std::cout << "Service  " << produit.conseilService() << "\n";
        }

        /**
         * @brief Demande confirmation avant d'effacer le catalogue et la cave.
         * @return Vrai si le rechargement peut avoir lieu.
         */
        auto confirmerRechargement() -> bool
        {
            if (_catalogue.vide() && _cave.vide()) {
                return true;
            }
            std::string reponse;
            if (!lireLigne(
                    "Recharger efface le catalogue et la cave. Confirmer (o/n) : ", reponse)) {
                return false;
            }
            return reponse == "o" || reponse == "O" || reponse == "oui";
        }

        /**
         * @brief Produit le prochain code, DC-01 puis DC-02, etc.
         * @return Le code attribué.
         */
        auto codeSuivant() -> std::string
        {
            std::string code = "DC-";
            if (_prochainCode < 10) {
                code += '0';
            }
            code += std::to_string(_prochainCode);
            ++_prochainCode;
            return code;
        }

        /**
         * @brief Contrôle l'exemple chargé : tailles, parents, tri, garde, losange.
         * @return Le nombre d'échecs.
         */
        [[nodiscard]] static auto verifierDomaine() -> int
        {
            int echecs = 0;
            auto check = [&](bool reussi, const char *message) -> void {
                if (!reussi) {
                    std::cerr << "Échec : " << message << "\n";
                    ++echecs;
                }
            };

            // verifier() est const, le chargement de démo se fait sur une copie locale.
            Domaine essai;
            {
                SilenceJournal const silence(essai._journal);
                essai.chargerExemple();
            }
            check(essai._catalogue.taille() == 15, "15 cépages dans l'exemple");
            check(essai._cave.taille() == 4, "4 bouteilles dans l'exemple");

            const Cepage *chardonnay = essai._catalogue.chercher(sondeCepage("chardonnay"));
            check(chardonnay != nullptr && chardonnay->parentGauche() == "Pinot noir"
                    && chardonnay->parentDroit() == "Gouais blanc",
                "parents du Chardonnay");

            const Cepage *muller = essai._catalogue.chercher(sondeCepage("Muller-Thurgau"));
            check(muller != nullptr && muller->nom() == "Müller-Thurgau", "recherche sans tréma");

            std::string precedent;
            bool trie = true;
            essai._catalogue.parcoursInfixe([&](const Cepage &cepage) -> void {
                if (!precedent.empty() && clefDe(cepage.nom()) < clefDe(precedent)) {
                    trie = false;
                }
                precedent = cepage.nom();
            });
            check(trie, "infixe trié par la clé sans accent");

            bool vuVin = false;
            bool vuEff = false;
            bool vuMoi = false;
            bool gardeDepassee = false;
            essai._cave.pourChaque([&](std::size_t, const std::shared_ptr<Produit> &vin,
                                       const void *, const void *) -> void {
                if (vin->nomClasse() == "Vin") {
                    vuVin = true;
                } else if (vin->nomClasse() == "VinEffervescent") {
                    vuEff = true;
                } else if (vin->nomClasse() == "VinMoelleux") {
                    vuMoi = true;
                }
                if (const auto *peri = dynamic_cast<const Perissable *>(vin.get());
                    peri && (peri->horsGarde(ANNEE))) {
                    gardeDepassee = true;
                }

                check(memeProduit(dynamic_cast<const Vin &>(*vin)), "un seul sous-objet Produit");
            });
            check(vuVin && vuEff && vuMoi, "les trois classes sont dans la cave");
            check(gardeDepassee, "le Layon 1990 est hors garde");

            const std::shared_ptr<Produit> &premier = *essai._cave.en(0);
            const std::shared_ptr<Produit> &dernier = *essai._cave.en(3);
            check(premier->conseilService() != dernier->conseilService(),
                "le conseil dépend de la classe réelle");

            essai.construireGenealogie("Müller-Thurgau");
            check(essai._genealogie.taille() == 5, "généalogie du Müller-Thurgau : 5 nœuds");
            check(essai._genealogie.hauteur() == 3, "généalogie du Müller-Thurgau : hauteur 3");
            return echecs;
        }

        JournalPasAPas _journal;                      /**< Journal de la séance. */
        ArbreRecherche<Cepage> _catalogue;            /**< Catalogue, trié par le nom. */
        ArbreBinaire<std::string> _genealogie;        /**< Dernière généalogie construite. */
        ListeChainee<std::shared_ptr<Produit>> _cave; /**< Bouteilles, dans l'ordre des verres. */
        int _prochainCode = 1;                        /**< Prochain numéro de code DC-xx. */

        /**
         * @brief Lit une ligne, sans les espaces de bord.
         * @param invite Texte affiché avant la saisie.
         * @param sortie Ligne lue.
         * @return Faux si l'entrée se ferme.
         */
        static auto lireLigne(const std::string &invite, std::string &sortie) -> bool
        {
            std::cout << invite << std::flush;
            if (!std::getline(std::cin, sortie)) {
                return false;
            }
            sortie = sansBords(sortie);
            if (!entreeInteractive()) {
                std::cout << sortie << "\n";
            }
            return true;
        }

        /**
         * @brief Lit une ligne non vide.
         * @param invite Texte affiché avant la saisie.
         * @param sortie Ligne lue.
         * @return Faux si l'entrée se ferme.
         */
        auto lireObligatoire(const std::string &invite, std::string &sortie) const -> bool
        {
            for (;;) {
                if (!lireLigne(invite, sortie)) {
                    return false;
                }
                if (!sortie.empty()) {
                    return true;
                }
                std::cout << "Ce champ ne peut pas être vide.\n";
            }
        }

        /**
         * @brief Lit le numéro d'un choix de menu.
         * @param choix Entier lu.
         * @return Faux si l'entrée se ferme.
         */
        auto lireChoix(int &choix) const -> bool
        {
            for (;;) {
                std::string ligne;
                if (!lireLigne("Choix : ", ligne)) {
                    return false;
                }
                try {
                    std::size_t pos = 0;
                    const int valeur = std::stoi(ligne, &pos);
                    if (pos == ligne.size()) {
                        choix = valeur;
                        return true;
                    }
                } catch (const std::exception &) {}
                std::cout << "Il me faut le numéro du choix.\n";
            }
        }

        /**
         * @brief Lit un entier dans un intervalle fermé.
         * @param invite Texte affiché avant la saisie.
         * @param min Borne basse.
         * @param max Borne haute.
         * @param valeur Entier lu.
         * @return Faux si l'entrée se ferme.
         */
        auto lireEntierBorne(const std::string &invite, int min, int max, int &valeur) const
            -> bool
        {
            for (;;) {
                std::string ligne;
                if (!lireLigne(invite, ligne)) {
                    return false;
                }
                try {
                    std::size_t pos = 0;
                    const int valeurLue = std::stoi(ligne, &pos);
                    if (pos == ligne.size() && valeurLue >= min && valeurLue <= max) {
                        valeur = valeurLue;
                        return true;
                    }
                } catch (const std::exception &) {}
                std::cout << "Entier attendu entre " << min << " et " << max << ".\n";
            }
        }

        /**
         * @brief Lit un nombre dans un intervalle fermé. La virgule est acceptée.
         * @param invite Texte affiché avant la saisie.
         * @param min Borne basse.
         * @param max Borne haute.
         * @param valeur Nombre lu.
         * @return Faux si l'entrée se ferme.
         */
        auto lireDoubleBorne(
            const std::string &invite, double min, double max, double &valeur) const -> bool
        {
            for (;;) {
                std::string ligne;
                if (!lireLigne(invite, ligne)) {
                    return false;
                }
                for (char &caractere : ligne) {
                    if (caractere == ',') {
                        caractere = '.';
                    }
                }
                try {
                    std::size_t pos = 0;
                    const double valeurLue = std::stod(ligne, &pos);
                    if (pos == ligne.size() && valeurLue >= min && valeurLue <= max) {
                        valeur = valeurLue;
                        return true;
                    }
                } catch (const std::exception &) {}
                std::cout << "Nombre attendu entre " << min << " et " << max << ".\n";
            }
        }

        /**
         * @brief Lit un index d'insertion. Une ligne vide veut dire la fin.
         * @param invite Texte affiché avant la saisie.
         * @param index Index lu, ou la taille actuelle si la ligne est vide.
         * @return Faux si l'entrée se ferme.
         */
        auto lireIndexOuFin(const std::string &invite, int &index) const -> bool
        {
            const int max = static_cast<int>(_cave.taille());
            for (;;) {
                std::string ligne;
                if (!lireLigne(invite, ligne)) {
                    return false;
                }
                if (ligne.empty()) {
                    index = max;
                    return true;
                }
                try {
                    std::size_t pos = 0;
                    const int valeurLue = std::stoi(ligne, &pos);
                    if (pos == ligne.size() && valeurLue >= 0 && valeurLue <= max) {
                        index = valeurLue;
                        return true;
                    }
                } catch (const std::exception &) {}
                std::cout << "Index entre 0 et " << max << ", ou une ligne vide pour la fin.\n";
            }
        }
    };

    /**
     * @brief Ajoute un mot à une phrase, avec un espace si besoin.
     * @param texte Phrase en cours de construction.
     * @param morceau Mot à ajouter.
     */
    void joindre(std::string &texte, const std::string &morceau)
    {
        if (!texte.empty()) {
            texte += ' ';
        }
        texte += morceau;
    }

    /**
     * @brief Contrôle la liste, l'arbre de recherche, l'héritage et le weak_ptr.
     * @return Le nombre d'échecs.
     */
    auto verifierStructures() -> int
    {
        int echecs = 0;
        auto const check = [&](bool reussi, const char *message) -> void {
            if (!reussi) {
                std::cerr << "Échec : " << message << "\n";
                ++echecs;
            }
        };

        ArbreRecherche<std::string> arbre;
        arbre.definirAvant([](const std::string &premier, const std::string &second) -> bool {
            return premier < second;
        });
        arbre.definirLibelle([](const std::string &nom) -> std::string { return nom; });
        for (const char *nom : {"M", "D", "T", "B", "F", "R", "Z"}) {
            check(arbre.inserer(nom), "insertion dans l'arbre de test");
        }
        check(!arbre.inserer("M"), "le doublon est refusé");
        check(arbre.taille() == 7, "taille 7");

        std::string infixe;
        arbre.parcoursInfixe([&](const std::string &nom) -> void { infixe += nom; });
        check(infixe == "BDFMRTZ", "infixe trié");

        check(arbre.retirer("B"), "retrait d'une feuille");
        check(arbre.chercher("B") == nullptr, "la feuille n'est plus là");

        check(arbre.retirer("M"), "retrait d'un nœud à deux fils");
        std::string apres;
        arbre.parcoursPrefixe([&](const std::string &nom) -> void { joindre(apres, nom); });
        check(apres == "R D F T Z", "le successeur infixe a pris la place de la racine");
        check(arbre.taille() == 5, "taille après deux retraits");

        ArbreRecherche<std::string> unFils;
        unFils.definirAvant([](const std::string &premier, const std::string &second) -> bool {
            return premier < second;
        });
        unFils.definirLibelle([](const std::string &nom) -> std::string { return nom; });
        for (const char *nom : {"B", "A", "C", "D"}) {
            unFils.inserer(nom);
        }
        check(unFils.retirer("C"), "retrait d'un nœud à un fils");
        std::string prefixe;
        unFils.parcoursPrefixe([&](const std::string &nom) -> void { joindre(prefixe, nom); });
        check(prefixe == "B A D", "le fils unique a remonté");

        ListeChainee<int> liste;
        check(liste.inserer(0, 10), "insertion en tête");
        check(liste.inserer(1, 30), "insertion en fin");
        check(liste.inserer(1, 20), "insertion au milieu");
        check(liste.taille() == 3 && (liste.en(0) != nullptr) && *liste.en(0) == 10
                && *liste.en(1) == 20 && *liste.en(2) == 30,
            "ordre 10, 20, 30");
        auto retire = liste.retirer(0);
        check(retire && *retire == 10 && (liste.en(0) != nullptr) && *liste.en(0) == 20,
            "retrait de la tête");
        check(!liste.inserer(9, 1), "index trop grand refusé");

        auto const sec = std::make_shared<Vin>(
            "Essai", "T-1", 10, 12, 750, 2020, 10, "Chardonnay", "Essai", "blanc");
        auto bulles = std::make_shared<VinEffervescent>("Bulles", "T-2", 10, 12, 750, 2020, 10,
            "Chardonnay", "Essai", "blanc", 6, "traditionnelle");
        auto const doux = std::make_shared<VinMoelleux>(
            "Doux", "T-3", 10, 12, 750, 1990, 30, "Chenin blanc", "Essai", "blanc", 80);
        const Produit &commeProduit = *bulles;
        check(commeProduit.nomClasse() == "VinEffervescent", "polymorphisme sur Produit&");
        check(sec->conseilService() != bulles->conseilService()
                && bulles->conseilService() != doux->conseilService(),
            "trois conseils différents");
        check(memeProduit(*sec) && memeProduit(*bulles) && memeProduit(*doux), "héritage virtuel");
        check(!sec->horsGarde(ANNEE) && doux->horsGarde(ANNEE), "fenêtre de garde");

        std::weak_ptr<Produit> const faible = bulles;
        check(!faible.expired(), "weak_ptr encore valide");
        bulles.reset();
        check(faible.expired(), "weak_ptr expiré quand le shared_ptr lâche l'objet");
        return echecs;
    }

} // namespace

/**
 * @brief Lance le domaine.
 * @param argc Nombre d'arguments, comme pour main.
 * @param argv Arguments. `--verifier` lance les contrôles sans menu.
 * @return 0 si tout s'est bien passé, 1 si une vérification a échoué.
 */
auto lancer(int argc, char *const *argv) -> int
{
    bool verifier = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--verifier") {
            verifier = true;
        }
    }

    if (verifier) {
        Domaine const domaine;
        return domaine.verifier();
    }

    Domaine domaine;
    domaine.chargerExemple();
    domaine.annoncer();
    return domaine.boucle();
}
