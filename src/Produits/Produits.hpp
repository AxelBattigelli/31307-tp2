/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Hiérarchie Produit, Boisson, Perissable et vins
*/

#pragma once

#include <ostream>
#include <string>

/**
 * @file Produits.hpp
 * @brief Hiérarchie des produits de la cave.
 *
 * Hiérarchie du domaine.
 *
 *                 Produit
 *            Boisson     Perissable      héritage virtuel
 *                   Vin                  héritage multiple
 *      VinEffervescent   VinMoelleux      héritage simple
 *
 * Un vin est une boisson et un produit périssable. Sans virtual sur
 * Produit, chaque bouteille porterait deux noms et deux prix.
 */

/**
 * @class Produit
 * @brief Fiche commune à tout ce qui entre en cave : nom, code, prix.
 *
 * Classe abstraite. La cave la tient par un shared_ptr, et les méthodes
 * decrire, famille, conseilService et nomClasse sont choisies à
 * l'exécution. Copie et déplacement sont interdits : copier un vin par
 * valeur le trancherait en Produit.
 */
class Produit {
  public:
    /**
     * @brief Construit la fiche commune.
     * @param nom Nom commercial.
     * @param code Code interne, par exemple DC-01.
     * @param prix Prix en dollars.
     */
    Produit(std::string nom, std::string code, double prix);

    /** @brief Destructeur virtuel, pour détruire un vin via Produit. */
    virtual ~Produit() = default;

    Produit(const Produit &) = delete;
    Produit &operator=(const Produit &) = delete;
    Produit(Produit &&) = delete;
    Produit &operator=(Produit &&) = delete;

    /** @brief Nom commercial. */
    const std::string &nom() const;
    /** @brief Code interne. */
    const std::string &code() const;
    /** @brief Prix en dollars. */
    double prix() const;

    /**
     * @brief Écrit la fiche complète sur un flux.
     * @param os Flux de sortie.
     */
    virtual void decrire(std::ostream &os) const = 0;

    /** @brief Famille affichée, par exemple « vin tranquille ». */
    virtual std::string famille() const = 0;

    /** @brief Conseil de service, choisi par la classe réelle. */
    virtual std::string conseilService() const = 0;

    /** @brief Nom de la classe réelle, pour le menu et les contrôles. */
    virtual std::string nomClasse() const = 0;

  protected:
    std::string nom_;  /**< Nom commercial. */
    std::string code_; /**< Code interne. */
    double prix_;      /**< Prix en dollars. */
};

/**
 * @class Boisson
 * @brief Produit qui se boit : degré d'alcool et volume.
 *
 * Hérite virtuellement de Produit, pour que Vin n'ait qu'une seule
 * sous-partie Produit.
 */
class Boisson : virtual public Produit {
  public:
    /**
     * @brief Construit la partie boisson.
     * @param nom Nom commercial, transmis à Produit.
     * @param code Code interne, transmis à Produit.
     * @param prix Prix en dollars, transmis à Produit.
     * @param degre Degré d'alcool, en pourcentage.
     * @param volumeMl Volume en millilitres.
     */
    Boisson(
        const std::string &nom, const std::string &code, double prix, double degre, int volumeMl);

    /** @brief Degré d'alcool, en pourcentage. */
    double degre() const;
    /** @brief Volume en millilitres. */
    int volumeMl() const;

  protected:
    double degre_; /**< Degré d'alcool, en pourcentage. */
    int volumeMl_; /**< Volume en millilitres. */
};

/**
 * @class Perissable
 * @brief Produit dont la garde a une fenêtre : millésime et durée.
 *
 * Hérite virtuellement de Produit, pour le même losange que Boisson.
 */
class Perissable : virtual public Produit {
  public:
    /**
     * @brief Construit la partie périssable.
     * @param nom Nom commercial, transmis à Produit.
     * @param code Code interne, transmis à Produit.
     * @param prix Prix en dollars, transmis à Produit.
     * @param annee Millésime.
     * @param gardeAnnees Durée de garde, en années.
     */
    Perissable(
        const std::string &nom, const std::string &code, double prix, int annee, int gardeAnnees);

    /** @brief Millésime. */
    int annee() const;
    /** @brief Durée de garde, en années. */
    int gardeAnnees() const;

    /**
     * @brief Indique si la garde est dépassée.
     * @param anneeCourante Année de référence, 2026 dans le programme.
     * @return Vrai si annee + garde est strictement avant anneeCourante.
     *
     * L'année annee + garde est encore bonne. 1990 gardé 30 ans
     * sort de fenêtre à partir de 2021, pas dès 2020.
     */
    bool horsGarde(int anneeCourante) const;

  protected:
    int annee_;       /**< Millésime. */
    int gardeAnnees_; /**< Durée de garde, en années. */
};

/**
 * @class Vin
 * @brief Vin tranquille : boisson et produit périssable.
 *
 * Héritage multiple. Les constructeurs de Vin, VinEffervescent et
 * VinMoelleux initialisent Produit eux-mêmes, parce que Produit est
 * une base virtuelle.
 */
class Vin : public Boisson, public Perissable {
  public:
    /**
     * @brief Construit un vin tranquille.
     * @param nom Nom commercial.
     * @param code Code interne.
     * @param prix Prix en dollars.
     * @param degre Degré d'alcool, en pourcentage.
     * @param volumeMl Volume en millilitres.
     * @param annee Millésime.
     * @param gardeAnnees Durée de garde, en années.
     * @param cepage Nom du cépage.
     * @param appellation Appellation.
     * @param robe Couleur, blanc ou rouge dans l'exemple.
     */
    Vin(std::string nom, std::string code, double prix, double degre, int volumeMl, int annee,
        int gardeAnnees, std::string cepage, std::string appellation, std::string robe);

    void decrire(std::ostream &os) const override;
    std::string famille() const override;
    std::string conseilService() const override;
    std::string nomClasse() const override;

    /** @brief Nom du cépage. */
    const std::string &cepage() const;
    /** @brief Appellation. */
    const std::string &appellation() const;
    /** @brief Robe. */
    const std::string &robe() const;

  protected:
    /**
     * @brief Écrit les champs communs à tous les vins.
     * @param os Flux de sortie.
     *
     * VinEffervescent et VinMoelleux appellent cette fonction, puis
     * ajoutent leurs propres lignes.
     */
    void decrireCommun(std::ostream &os) const;

    std::string cepage_;      /**< Nom du cépage. */
    std::string appellation_; /**< Appellation. */
    std::string robe_;        /**< Robe. */
};

/**
 * @class VinEffervescent
 * @brief Vin à bulles. Héritage simple depuis Vin.
 */
class VinEffervescent : public Vin {
  public:
    /**
     * @brief Construit un vin effervescent.
     * @param nom Nom commercial.
     * @param code Code interne.
     * @param prix Prix en dollars.
     * @param degre Degré d'alcool, en pourcentage.
     * @param volumeMl Volume en millilitres.
     * @param annee Millésime.
     * @param gardeAnnees Durée de garde, en années.
     * @param cepage Nom du cépage.
     * @param appellation Appellation.
     * @param robe Couleur.
     * @param pression Pression en bar.
     * @param methode Méthode d'élaboration, par exemple traditionnelle.
     */
    VinEffervescent(std::string nom, std::string code, double prix, double degre, int volumeMl,
        int annee, int gardeAnnees, std::string cepage, std::string appellation, std::string robe,
        double pression, std::string methode);

    void decrire(std::ostream &os) const override;
    std::string famille() const override;
    std::string conseilService() const override;
    std::string nomClasse() const override;

  private:
    double pression_;     /**< Pression en bar. */
    std::string methode_; /**< Méthode d'élaboration. */
};

/**
 * @class VinMoelleux
 * @brief Vin moelleux, avec un sucre résiduel. Héritage simple depuis Vin.
 */
class VinMoelleux : public Vin {
  public:
    /**
     * @brief Construit un vin moelleux.
     * @param nom Nom commercial.
     * @param code Code interne.
     * @param prix Prix en dollars.
     * @param degre Degré d'alcool, en pourcentage.
     * @param volumeMl Volume en millilitres.
     * @param annee Millésime.
     * @param gardeAnnees Durée de garde, en années.
     * @param cepage Nom du cépage.
     * @param appellation Appellation.
     * @param robe Couleur.
     * @param sucreResiduel Sucre résiduel, en grammes par litre.
     */
    VinMoelleux(std::string nom, std::string code, double prix, double degre, int volumeMl,
        int annee, int gardeAnnees, std::string cepage, std::string appellation, std::string robe,
        int sucreResiduel);

    void decrire(std::ostream &os) const override;
    std::string famille() const override;
    std::string conseilService() const override;
    std::string nomClasse() const override;

  private:
    int sucreResiduel_; /**< Sucre résiduel, en grammes par litre. */
};

/**
 * @brief Vérifie que les deux chemins d'héritage visent le même Produit.
 * @param vin Vin dont on compare les adresses.
 * @return Vrai si Boisson et Perissable mènent au même sous-objet Produit.
 *
 * Les deux chemins Boisson et Perissable doivent viser le même Produit.
 */
bool memeProduit(const Vin &vin);
