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
    auto operator=(const Produit &) -> Produit & = delete;
    Produit(Produit &&) = delete;
    auto operator=(Produit &&) -> Produit & = delete;

    /** @brief Nom commercial. */
    [[nodiscard]] auto nom() const -> const std::string &;
    /** @brief Code interne. */
    [[nodiscard]] auto code() const -> const std::string &;
    /** @brief Prix en dollars. */
    [[nodiscard]] auto prix() const -> double;

    /**
     * @brief Écrit la fiche complète sur un flux.
     * @param flux Flux de sortie.
     */
    virtual void decrire(std::ostream &flux) const = 0;

    /** @brief Famille affichée, par exemple « vin tranquille ». */
    [[nodiscard]] virtual auto famille() const -> std::string = 0;

    /** @brief Conseil de service, choisi par la classe réelle. */
    [[nodiscard]] virtual auto conseilService() const -> std::string = 0;

    /** @brief Nom de la classe réelle, pour le menu et les contrôles. */
    [[nodiscard]] virtual auto nomClasse() const -> std::string = 0;

  private:
    std::string _nom;  /**< Nom commercial. */
    std::string _code; /**< Code interne. */
    double _prix;      /**< Prix en dollars. */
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
    [[nodiscard]] auto degre() const -> double;
    /** @brief Volume en millilitres. */
    [[nodiscard]] auto volumeMl() const -> int;

  private:
    double _degre; /**< Degré d'alcool, en pourcentage. */
    int _volumeMl; /**< Volume en millilitres. */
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
    [[nodiscard]] auto annee() const -> int;
    /** @brief Durée de garde, en années. */
    [[nodiscard]] auto gardeAnnees() const -> int;

    /**
     * @brief Indique si la garde est dépassée.
     * @param anneeCourante Année de référence, 2026 dans le programme.
     * @return Vrai si annee + garde est strictement avant anneeCourante.
     *
     * L'année annee + garde est encore bonne. 1990 gardé 30 ans
     * sort de fenêtre à partir de 2021, pas dès 2020.
     */
    [[nodiscard]] auto horsGarde(int anneeCourante) const -> bool;

  private:
    int _annee;       /**< Millésime. */
    int _gardeAnnees; /**< Durée de garde, en années. */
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
    Vin(const std::string &nom, const std::string &code, double prix, double degre, int volumeMl,
        int annee, int gardeAnnees, std::string cepage, std::string appellation, std::string robe);

    void decrire(std::ostream &flux) const override;
    [[nodiscard]] auto famille() const -> std::string override;
    [[nodiscard]] auto conseilService() const -> std::string override;
    [[nodiscard]] auto nomClasse() const -> std::string override;

    /** @brief Nom du cépage. */
    [[nodiscard]] auto cepage() const -> const std::string &;
    /** @brief Appellation. */
    [[nodiscard]] auto appellation() const -> const std::string &;
    /** @brief Robe. */
    [[nodiscard]] auto robe() const -> const std::string &;

  protected:
    /**
     * @brief Écrit les champs communs à tous les vins.
     * @param flux Flux de sortie.
     *
     * VinEffervescent et VinMoelleux appellent cette fonction, puis
     * ajoutent leurs propres lignes.
     */
    void decrireCommun(std::ostream &flux) const;

  private:
    std::string _cepage;      /**< Nom du cépage. */
    std::string _appellation; /**< Appellation. */
    std::string _robe;        /**< Robe. */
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
    VinEffervescent(const std::string &nom, const std::string &code, double prix, double degre,
        int volumeMl, int annee, int gardeAnnees, std::string cepage, std::string appellation,
        std::string robe, double pression, std::string methode);

    void decrire(std::ostream &flux) const override;
    [[nodiscard]] auto famille() const -> std::string override;
    [[nodiscard]] auto conseilService() const -> std::string override;
    [[nodiscard]] auto nomClasse() const -> std::string override;

  private:
    double _pression;     /**< Pression en bar. */
    std::string _methode; /**< Méthode d'élaboration. */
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
    VinMoelleux(const std::string &nom, const std::string &code, double prix, double degre,
        int volumeMl, int annee, int gardeAnnees, std::string cepage, std::string appellation,
        std::string robe, int sucreResiduel);

    void decrire(std::ostream &flux) const override;
    [[nodiscard]] auto famille() const -> std::string override;
    [[nodiscard]] auto conseilService() const -> std::string override;
    [[nodiscard]] auto nomClasse() const -> std::string override;

  private:
    int _sucreResiduel; /**< Sucre résiduel, en grammes par litre. */
};

/**
 * @brief Vérifie que les deux chemins d'héritage visent le même Produit.
 * @param vin Vin dont on compare les adresses.
 * @return Vrai si Boisson et Perissable mènent au même sous-objet Produit.
 *
 * Les deux chemins Boisson et Perissable doivent viser le même Produit.
 */
auto memeProduit(const Vin &vin) -> bool;
