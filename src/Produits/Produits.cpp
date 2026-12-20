/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation de la hiérarchie des produits
*/

#include "Produits/Produits.hpp"

#include <iomanip>
#include <sstream>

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
    std::string monnaie(double prix)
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
    std::string alcool(double degre)
    {
        std::ostringstream flux;
        flux << std::fixed << std::setprecision(1) << degre << " %";
        return flux.str();
    }

} // namespace

const std::string &Produit::nom() const
{
    return nom_;
}

const std::string &Produit::code() const
{
    return code_;
}

double Produit::prix() const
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

double Boisson::degre() const
{
    return degre_;
}

int Boisson::volumeMl() const
{
    return volumeMl_;
}

Perissable::Perissable(
    const std::string &nom, const std::string &code, double prix, int annee, int gardeAnnees)
    : Produit(nom, code, prix), annee_(annee), gardeAnnees_(gardeAnnees)
{}

int Perissable::annee() const
{
    return annee_;
}

int Perissable::gardeAnnees() const
{
    return gardeAnnees_;
}

bool Perissable::horsGarde(int anneeCourante) const
{
    return annee_ + gardeAnnees_ < anneeCourante;
}

Vin::Vin(std::string nom, std::string code, double prix, double degre, int volumeMl, int annee,
    int gardeAnnees, std::string cepage, std::string appellation, std::string robe)
    : Produit(nom, code, prix), Boisson(nom, code, prix, degre, volumeMl),
      Perissable(nom, code, prix, annee, gardeAnnees), cepage_(std::move(cepage)),
      appellation_(std::move(appellation)), robe_(std::move(robe))
{}

const std::string &Vin::cepage() const
{
    return cepage_;
}

const std::string &Vin::appellation() const
{
    return appellation_;
}

const std::string &Vin::robe() const
{
    return robe_;
}

void Vin::decrireCommun(std::ostream &os) const
{
    os << nom_ << "  [" << code_ << "]\n";
    os << "  cépage       " << cepage_ << "\n";
    os << "  appellation  " << appellation_ << "\n";
    os << "  robe         " << robe_ << "\n";
    os << "  millésime    " << annee_ << "\n";
    os << "  alcool       " << alcool(degre_) << "\n";
    os << "  volume       " << volumeMl_ << " ml\n";
    os << "  prix         " << monnaie(prix_) << "\n";
    os << "  garde        " << gardeAnnees_ << " ans\n";
}

void Vin::decrire(std::ostream &os) const
{
    decrireCommun(os);
}

std::string Vin::famille() const
{
    return "vin tranquille";
}

std::string Vin::conseilService() const
{
    if (robe_ == "rouge") {
        return "Servir entre 16 et 18 °C. Un passage en carafe aide les millésimes jeunes.";
    }
    return "Servir entre 10 et 12 °C, dans un verre à blanc.";
}

std::string Vin::nomClasse() const
{
    return "Vin";
}

VinEffervescent::VinEffervescent(std::string nom, std::string code, double prix, double degre,
    int volumeMl, int annee, int gardeAnnees, std::string cepage, std::string appellation,
    std::string robe, double pression, std::string methode)
    : Produit(nom, code, prix), Vin(nom, code, prix, degre, volumeMl, annee, gardeAnnees,
                                    std::move(cepage), std::move(appellation), std::move(robe)),
      pression_(pression), methode_(std::move(methode))
{}

void VinEffervescent::decrire(std::ostream &os) const
{
    decrireCommun(os);
    std::ostringstream pression;
    pression << std::fixed << std::setprecision(1) << pression_;
    os << "  méthode      " << methode_ << "\n";
    os << "  pression     " << pression.str() << " bar\n";
}

std::string VinEffervescent::famille() const
{
    return "vin effervescent";
}

std::string VinEffervescent::conseilService() const
{
    std::ostringstream flux;
    flux << std::fixed << std::setprecision(1) << pression_;
    return "Flûte, entre 8 et 10 °C. Ne pas carafer : la bulle (" + flux.str() + " bar, méthode "
        + methode_ + ") fait partie du vin.";
}

std::string VinEffervescent::nomClasse() const
{
    return "VinEffervescent";
}

VinMoelleux::VinMoelleux(std::string nom, std::string code, double prix, double degre,
    int volumeMl, int annee, int gardeAnnees, std::string cepage, std::string appellation,
    std::string robe, int sucreResiduel)
    : Produit(nom, code, prix), Vin(nom, code, prix, degre, volumeMl, annee, gardeAnnees,
                                    std::move(cepage), std::move(appellation), std::move(robe)),
      sucreResiduel_(sucreResiduel)
{}

void VinMoelleux::decrire(std::ostream &os) const
{
    decrireCommun(os);
    os << "  sucre        " << sucreResiduel_ << " g/L\n";
}

std::string VinMoelleux::famille() const
{
    return "vin moelleux";
}

std::string VinMoelleux::conseilService() const
{
    return "Verre à blanc, entre 8 et 10 °C. À " + std::to_string(sucreResiduel_)
        + " g/L de sucre résiduel, il tient le foie gras ou un fromage bleu.";
}

std::string VinMoelleux::nomClasse() const
{
    return "VinMoelleux";
}

bool memeProduit(const Vin &vin)
{
    const Produit *parBoisson = static_cast<const Boisson *>(&vin);
    const Produit *parPerissable = static_cast<const Perissable *>(&vin);
    return parBoisson == parPerissable;
}
