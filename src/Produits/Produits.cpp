/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation de la hiérarchie des produits
*/

#include "Produits/Produits.hpp"

#include <iomanip>
#include <ios>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>

/**
 * @file Produits.cpp
 * @brief Implémentation de la hiérarchie des produits.
 */

namespace
{

    /**
     * @brief Formate un prix avec deux décimales et le signe dollar.
     * @param prix Prix en dollars.
     * @return Texte du type « 64.00 $ ».
     */
    auto monnaie(double prix) -> std::string
    {
        std::ostringstream flux;
        flux << std::fixed << std::setprecision(2) << prix << " $";
        return flux.str();
    }

    /**
     * @brief Formate un degré d'alcool avec une décimale.
     * @param degre Degré en pourcentage.
     * @return Texte du type « 12.5 % ».
     */
    auto alcool(double degre) -> std::string
    {
        std::ostringstream flux;
        flux << std::fixed << std::setprecision(1) << degre << " %";
        return flux.str();
    }

} // namespace

auto Produit::nom() const -> const std::string &
{
    return nom_;
}

auto Produit::code() const -> const std::string &
{
    return code_;
}

auto Produit::prix() const -> double
{
    return prix_;
}

Produit::Produit(std::string nom, std::string code, double prix)
    : nom_(std::move(nom)), code_(std::move(code)), prix_(prix)
{}

Boisson::Boisson(
    const std::string &nom, const std::string &code, double prix, double degre, int volumeMl)
    : Produit(nom, code, prix), degre_(degre), volumeMl_(volumeMl)
{}

auto Boisson::degre() const -> double
{
    return degre_;
}

auto Boisson::volumeMl() const -> int
{
    return volumeMl_;
}

Perissable::Perissable(
    const std::string &nom, const std::string &code, double prix, int annee, int gardeAnnees)
    : Produit(nom, code, prix), annee_(annee), gardeAnnees_(gardeAnnees)
{}

auto Perissable::annee() const -> int
{
    return annee_;
}

auto Perissable::gardeAnnees() const -> int
{
    return gardeAnnees_;
}

auto Perissable::horsGarde(int anneeCourante) const -> bool
{
    return annee_ + gardeAnnees_ < anneeCourante;
}

Vin::Vin(const std::string &nom, const std::string &code, double prix, double degre, int volumeMl,
    int annee, int gardeAnnees, std::string cepage, std::string appellation, std::string robe)
    : Produit(nom, code, prix), Boisson(nom, code, prix, degre, volumeMl),
      Perissable(nom, code, prix, annee, gardeAnnees), cepage_(std::move(cepage)),
      appellation_(std::move(appellation)), robe_(std::move(robe))
{}

auto Vin::cepage() const -> const std::string &
{
    return cepage_;
}

auto Vin::appellation() const -> const std::string &
{
    return appellation_;
}

auto Vin::robe() const -> const std::string &
{
    return robe_;
}

void Vin::decrireCommun(std::ostream &flux) const
{
    flux << nom_ << "  [" << code_ << "]\n";
    flux << "  cépage       " << cepage_ << "\n";
    flux << "  appellation  " << appellation_ << "\n";
    flux << "  robe         " << robe_ << "\n";
    flux << "  millésime    " << annee_ << "\n";
    flux << "  alcool       " << alcool(degre_) << "\n";
    flux << "  volume       " << volumeMl_ << " ml\n";
    flux << "  prix         " << monnaie(prix_) << "\n";
    flux << "  garde        " << gardeAnnees_ << " ans\n";
}

void Vin::decrire(std::ostream &flux) const
{
    decrireCommun(flux);
}

auto Vin::famille() const -> std::string
{
    return "vin tranquille";
}

auto Vin::conseilService() const -> std::string
{
    if (robe_ == "rouge") {
        return "Servir entre 16 et 18 °C. Un passage en carafe aide les millésimes jeunes.";
    }
    return "Servir entre 10 et 12 °C, dans un verre à blanc.";
}

auto Vin::nomClasse() const -> std::string
{
    return "Vin";
}

VinEffervescent::VinEffervescent(const std::string &nom, const std::string &code, double prix,
    double degre, int volumeMl, int annee, int gardeAnnees, std::string cepage,
    std::string appellation, std::string robe, double pression, std::string methode)
    : Produit(nom, code, prix), Vin(nom, code, prix, degre, volumeMl, annee, gardeAnnees,
                                    std::move(cepage), std::move(appellation), std::move(robe)),
      pression_(pression), methode_(std::move(methode))
{}

void VinEffervescent::decrire(std::ostream &flux) const
{
    decrireCommun(flux);
    std::ostringstream pression;
    pression << std::fixed << std::setprecision(1) << pression_;
    flux << "  méthode      " << methode_ << "\n";
    flux << "  pression     " << pression.str() << " bar\n";
}

auto VinEffervescent::famille() const -> std::string
{
    return "vin effervescent";
}

auto VinEffervescent::conseilService() const -> std::string
{
    std::ostringstream flux;
    flux << std::fixed << std::setprecision(1) << pression_;
    return "Flûte, entre 8 et 10 °C. Ne pas carafer : la bulle (" + flux.str() + " bar, méthode "
        + methode_ + ") fait partie du vin.";
}

auto VinEffervescent::nomClasse() const -> std::string
{
    return "VinEffervescent";
}

VinMoelleux::VinMoelleux(const std::string &nom, const std::string &code, double prix,
    double degre, int volumeMl, int annee, int gardeAnnees, std::string cepage,
    std::string appellation, std::string robe, int sucreResiduel)
    : Produit(nom, code, prix), Vin(nom, code, prix, degre, volumeMl, annee, gardeAnnees,
                                    std::move(cepage), std::move(appellation), std::move(robe)),
      sucreResiduel_(sucreResiduel)
{}

void VinMoelleux::decrire(std::ostream &flux) const
{
    decrireCommun(flux);
    flux << "  sucre        " << sucreResiduel_ << " g/L\n";
}

auto VinMoelleux::famille() const -> std::string
{
    return "vin moelleux";
}

auto VinMoelleux::conseilService() const -> std::string
{
    return "Verre à blanc, entre 8 et 10 °C. À " + std::to_string(sucreResiduel_)
        + " g/L de sucre résiduel, il tient le foie gras ou un fromage bleu.";
}

auto VinMoelleux::nomClasse() const -> std::string
{
    return "VinMoelleux";
}

auto memeProduit(const Vin &vin) -> bool
{
    const Produit *parBoisson = static_cast<const Boisson *>(&vin);
    const Produit *parPerissable = static_cast<const Perissable *>(&vin);
    return parBoisson == parPerissable;
}
