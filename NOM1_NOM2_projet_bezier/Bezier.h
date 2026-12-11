/**
 * @file Bezier.h
 * @brief Courbe de Bezier lineaire ou quadratique, tracee avec l'algorithme de de Casteljau.
 */
#ifndef BEZIER_H
#define BEZIER_H

#include "Point.h"

/**
 * @brief Une courbe de Bezier lineaire (segment) ou quadratique (3 points).
 *
 * Une courbe lineaire est definie par deux points P0 et P1.
 * Une courbe quadratique est definie par deux extremites P0 et P1 et par un
 * point de controle C qui "attire" la courbe.
 */
class Bezier
{
public:
    /** @brief Construit un segment de (0,0) a (0,0). */
    Bezier();

    /**
     * @brief Cree une courbe de Bezier lineaire (un segment).
     * @param from Premiere extremite.
     * @param to Seconde extremite.
     * @return La courbe [from, to].
     */
    static Bezier line(const Point &from, const Point &to);

    /**
     * @brief Cree une courbe de Bezier quadratique.
     * @param from Premiere extremite.
     * @param control Point de controle.
     * @param to Seconde extremite.
     * @return La courbe quadratique correspondante.
     */
    static Bezier quadratic(const Point &from, const Point &control, const Point &to);

    /**
     * @brief Donne la premiere extremite.
     * @return Le point P0.
     */
    const Point &start() const { return start_; }

    /**
     * @brief Donne la seconde extremite.
     * @return Le point P1.
     */
    const Point &end() const { return end_; }

    /**
     * @brief Coupe la courbe en deux avec l'algorithme de de Casteljau.
     *
     * Le point de coupure est B(t). Les deux moities, ensemble, redonnent
     * exactement la courbe d'origine.
     * @param t Parametre de coupure dans [0, 1].
     * @param left Recoit la partie de P0 a B(t).
     * @param right Recoit la partie de B(t) a P1.
     */
    void split(double t, Bezier &left, Bezier &right) const;

    /**
     * @brief Indique si la courbe est assez plate pour etre confondue avec un segment.
     * @param epsilon Longueur maximale (en pixels) entre deux points consecutifs.
     * @return true si toutes les distances entre points consecutifs sont <= epsilon.
     */
    bool isFlat(double epsilon) const;

    /**
     * @brief Ajoute a une liste de points la version "segments" de la courbe.
     *
     * La courbe est coupee en deux (de Casteljau) tant qu'elle n'est pas
     * assez plate. Le point de depart n'est PAS ajoute (il appartient deja
     * a la courbe precedente), mais le point d'arrivee l'est.
     * @param out Liste de points a completer.
     * @param epsilon Finesse du trace, en pixels.
     * @param depth Profondeur de recursion deja atteinte (usage interne).
     */
    void flatten(Polygon &out, double epsilon, int depth = 0) const;

    /**
     * @brief Donne la courbe agrandie puis deplacee.
     * @param scale Facteur d'agrandissement.
     * @param dx Deplacement horizontal applique apres l'agrandissement.
     * @param dy Deplacement vertical applique apres l'agrandissement.
     * @return Une nouvelle courbe transformee.
     */
    Bezier transformed(double scale, double dx, double dy) const;

private:
    Point start_;   /**< Extremite P0. */
    Point control_; /**< Point de controle (milieu de P0 et P1 si lineaire). */
    Point end_;     /**< Extremite P1. */
    bool linear_;   /**< true si la courbe est un simple segment. */
};

#endif /* BEZIER_H */
