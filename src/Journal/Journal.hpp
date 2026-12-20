/*
** Axel BATTIGELLI, 2026
** Examen final - Complément en programmation
** File description:
** Journal du mode pas à pas
*/

#pragma once

#include <string>

/**
 * @file Journal.hpp
 * @brief Journal du mode pas à pas.
 */

/**
 * @class JournalPasAPas
 * @brief Journal du mode pas à pas.
 *
 * Quand il est fermé, les structures travaillent sans rien écrire : le
 * même code sert à la démo guidée et au chargement silencieux de
 * l'exemple.
 */
class JournalPasAPas {
  public:
    /**
     * @brief Ouvre ou ferme le journal.
     * @param actif Vrai pour écrire chaque pas.
     */
    void definirActif(bool actif);

    /**
     * @brief Indique si le journal écrit.
     * @return Vrai si les pas sont affichés.
     */
    [[nodiscard]] auto actif() const -> bool;

    /** @brief Inverse l'état ouvert / fermé. */
    void basculer();

    /**
     * @brief Ouvre une opération et remet le compteur de pas à zéro.
     * @param titre Titre affiché, par exemple « Insertion dans le catalogue ».
     */
    void operation(const std::string &titre);

    /**
     * @brief Écrit un pas numéroté, si le journal est ouvert.
     * @param message Texte du pas.
     */
    void pas(const std::string &message);

  private:
    bool _actif = false; /**< Vrai si les pas sont affichés. */
    int _etape = 0;      /**< Numéro du pas courant dans l'opération. */
};

/**
 * @class SilenceJournal
 * @brief Coupe le journal le temps d'un chargement en lot.
 *
 * Au destructeur, le journal reprend l'état où l'utilisateur l'avait
 * laissé. Copie interdite : deux gardes sur le même journal se
 * marcheraient dessus.
 */
class SilenceJournal {
  public:
    /**
     * @brief Ferme le journal et retient s'il était ouvert.
     * @param journal Journal à faire taire.
     */
    explicit SilenceJournal(JournalPasAPas &journal);

    /** @brief Remet le journal dans l'état d'avant le silence. */
    ~SilenceJournal();

    SilenceJournal(const SilenceJournal &) = delete;
    auto operator=(const SilenceJournal &) -> SilenceJournal & = delete;

  private:
    JournalPasAPas &_journal; /**< Journal gardé. */
    bool _etaitActif;         /**< État à restaurer. */
};
