/**
 * @file Point.h
 * @brief Point 2D et petites fonctions geometriques associees.
 */
#ifndef POINT_H
#define POINT_H

#include <cmath>
#include <vector>

/**
 * @brief Un point du plan, avec des coordonnees reelles.
 */
struct Point
{
    double x; /**< Abscisse (vers la droite). */
    double y; /**< Ordonnee (vers le bas, comme sur un ecran). */
};

/** @brief Un contour : une suite de points relies par des segments. */
typedef std::vector<Point> Polygon;

/** @brief Un ensemble de contours (ex. : l'exterieur et les trous d'une lettre). */
typedef std::vector<Polygon> Polygons;

/**
 * @brief Calcule le barycentre (1-t)*a + t*b de deux points.
 * @param a Premier point (obtenu pour t = 0).
 * @param b Second point (obtenu pour t = 1).
 * @param t Coefficient dans [0, 1].
 * @return Le point situe a la proportion t du segment [a, b].
 */
inline Point lerp(const Point &a, const Point &b, double t)
{
    Point result;
    result.x = a.x + t * (b.x - a.x);
    result.y = a.y + t * (b.y - a.y);
    return result;
}

/**
 * @brief Calcule la distance entre deux points.
 * @param a Premier point.
 * @param b Second point.
 * @return La distance euclidienne entre a et b.
 */
inline double distance(const Point &a, const Point &b)
{
    return std::hypot(b.x - a.x, b.y - a.y);
}

#endif /* POINT_H */
