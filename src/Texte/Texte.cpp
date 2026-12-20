/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Implémentation de l'affichage et des clés de tri
*/

#include "Texte/Texte.hpp"

#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>

/**
 * @file Texte.cpp
 * @brief Implémentation de l'affichage et des clés de tri.
 */

auto largeurAffichee(const std::string &texte) -> std::size_t
{
    std::size_t compte = 0;
    for (unsigned char const octet : texte) {
        if ((octet & 0xC0) != 0x80) {
            ++compte;
        }
    }
    return compte;
}

auto repeter(const std::string &morceau, std::size_t fois) -> std::string
{
    std::string resultat;
    resultat.reserve(morceau.size() * fois);
    for (std::size_t i = 0; i < fois; ++i) {
        resultat += morceau;
    }
    return resultat;
}

void bandeau(const std::string &titre)
{
    constexpr std::size_t largeur = 62;
    const std::size_t texte = largeurAffichee(titre);
    const std::size_t remplissage = texte + 2 < largeur ? largeur - texte - 2 : 0;
    std::cout << "┌" << repeter("─", largeur) << "┐\n";
    std::cout << "│ " << titre << std::string(remplissage, ' ') << " │\n";
    std::cout << "└" << repeter("─", largeur) << "┘\n";
}

void separateur()
{
    std::cout << repeter("─", 64) << "\n";
}

auto sansBords(std::string texte) -> std::string
{
    std::size_t debut = 0;
    while (debut < texte.size() && (std::isspace(static_cast<unsigned char>(texte[debut])) != 0)) {
        ++debut;
    }
    std::size_t fin = texte.size();
    while (fin > debut && (std::isspace(static_cast<unsigned char>(texte[fin - 1])) != 0)) {
        --fin;
    }
    return texte.substr(debut, fin - debut);
}

auto clefDe(const std::string &nom) -> std::string
{
    std::string sortie;
    sortie.reserve(nom.size());
    for (std::size_t i = 0; i < nom.size();) {
        const auto octet = static_cast<unsigned char>(nom[i]);
        if (octet < 128) {
            sortie.push_back(static_cast<char>(std::tolower(octet)));
            ++i;
            continue;
        }
        if ((octet & 0xE0) == 0xC0 && i + 1 < nom.size()) {
            const auto octetSuivant = static_cast<unsigned char>(nom[i + 1]);
            const unsigned int point = ((octet & 0x1FU) << 6) | (octetSuivant & 0x3FU);
            char remplacement = 0;
            switch (point) {
                case 0xE0:
                case 0xE2:
                case 0xE4:
                case 0xC0:
                case 0xC2:
                case 0xC4:
                    remplacement = 'a';
                    break;
                case 0xE7:
                case 0xC7:
                    remplacement = 'c';
                    break;
                case 0xE8:
                case 0xE9:
                case 0xEA:
                case 0xEB:
                case 0xC8:
                case 0xC9:
                case 0xCA:
                case 0xCB:
                    remplacement = 'e';
                    break;
                case 0xEE:
                case 0xEF:
                case 0xCE:
                case 0xCF:
                    remplacement = 'i';
                    break;
                case 0xF4:
                case 0xF6:
                case 0xD4:
                case 0xD6:
                    remplacement = 'o';
                    break;
                case 0xF9:
                case 0xFB:
                case 0xFC:
                case 0xD9:
                case 0xDB:
                case 0xDC:
                    remplacement = 'u';
                    break;
                default:
                    break;
            }
            if (remplacement != 0) {
                sortie.push_back(remplacement);
            } else {
                sortie.push_back(static_cast<char>(octet));
                sortie.push_back(static_cast<char>(octetSuivant));
            }
            i += 2;
            continue;
        }
        sortie.push_back(static_cast<char>(octet));
        ++i;
    }
    return sortie;
}
