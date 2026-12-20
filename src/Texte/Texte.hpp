/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Affichage et clés de tri
*/

#pragma once

#include <string>

/**
 * @file Texte.hpp
 * @brief Affichage et clés de tri.
 */

/**
 * @brief Largeur en caractères affichés, pas en octets.
 * @param texte Texte UTF-8.
 * @return Nombre de points de code.
 *
 * Les accents et les cadres Unicode comptent pour un, sinon les
 * bandeaux se décalent.
 */
auto largeurAffichee(const std::string &texte) -> std::size_t;

/**
 * @brief Répète un morceau de texte.
 * @param morceau Motif à répéter.
 * @param fois Nombre de répétitions.
 * @return La concaténation.
 */
auto repeter(const std::string &morceau, std::size_t fois) -> std::string;

/**
 * @brief Affiche un titre dans un cadre de 62 caractères.
 * @param titre Texte du bandeau.
 */
void bandeau(const std::string &titre);

/** @brief Affiche une ligne de séparation. */
void separateur();

/**
 * @brief Enlève les espaces en tête et en queue.
 * @param texte Texte saisi.
 * @return Le même texte, sans bords.
 */
auto sansBords(std::string texte) -> std::string;

/**
 * @brief Clé de tri et de recherche.
 * @param nom Nom saisi ou nom du catalogue.
 * @return Une clé en minuscules, accents courants rabattus.
 *
 * L'ordre des octets UTF-8 met « ü » après « z », donc
 * « Müller-Thurgau » se rangeait n'importe où. Je rabats les accents
 * courants pour que la recherche pardonne aussi une saisie sans tréma.
 */
auto clefDe(const std::string &nom) -> std::string;
