/**
 * @file Rasterizer.h
 * @brief Outils de dessin dans un Bitmap : lignes, remplissage, bordure.
 */
#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <vector>

#include "Bitmap.h"
#include "Color.h"
#include "Point.h"

/**
 * @brief Regroupe les algorithmes qui transforment des contours en pixels.
 *
 * Convention : dans un Point, le pixel (i, j) occupe le carre [i, i+1[ x [j, j+1[,
 * son centre est donc en (i + 0.5, j + 0.5).
 */
class Rasterizer
{
public:
    /**
     * @brief Trace un segment d'un pixel d'epaisseur (algorithme de Bresenham).
     * @param bitmap Bitmap dans lequel dessiner.
     * @param x0 Abscisse du pixel de depart.
     * @param y0 Ordonnee du pixel de depart.
     * @param x1 Abscisse du pixel d'arrivee.
     * @param y1 Ordonnee du pixel d'arrivee.
     * @param color Couleur du trait.
     */
    static void drawLine(Bitmap &bitmap, int x0, int y0, int x1, int y1, const Color &color);

    /**
     * @brief Trace les contours : chaque polygone est ferme et dessine segment par segment.
     * @param bitmap Bitmap dans lequel dessiner.
     * @param polygons Les contours a tracer.
     * @param color Couleur du trait.
     */
    static void drawPolygons(Bitmap &bitmap, const Polygons &polygons, const Color &color);

    /**
     * @brief Remplit l'interieur des contours (regle pair-impair).
     *
     * Un pixel est a l'interieur si une demi-droite partant de son centre
     * coupe un nombre impair de segments. Ainsi, le trou d'un "O" ou d'un "A"
     * reste vide.
     * @param bitmap Bitmap dans lequel dessiner.
     * @param polygons Les contours (exterieurs et trous).
     * @param color Couleur du remplissage.
     */
    static void fillPolygons(Bitmap &bitmap, const Polygons &polygons, const Color &color);

    /**
     * @brief Entoure d'une bordure tous les pixels d'une certaine couleur.
     *
     * Tout pixel qui n'est pas de la couleur inside, mais qui se trouve a une
     * distance inferieure ou egale a thickness d'un pixel inside, devient border.
     * @param bitmap Bitmap a modifier.
     * @param inside Couleur des pixels du caractere.
     * @param border Couleur de la bordure.
     * @param thickness Epaisseur de la bordure, en pixels.
     */
    static void addBorder(Bitmap &bitmap, const Color &inside, const Color &border, int thickness);

private:
    /**
     * @brief Calcule les abscisses ou les segments croisent la ligne horizontale y.
     * @param polygons Les contours.
     * @param y Ordonnee de la ligne horizontale.
     * @return Les abscisses des croisements, triees.
     */
    static std::vector<double> crossings(const Polygons &polygons, double y);

    /**
     * @brief Colorie les pixels du bitmap dont l'abscisse du centre est dans [xa, xb[.
     * @param bitmap Bitmap dans lequel dessiner.
     * @param row Numero de la ligne de pixels.
     * @param xa Abscisse de gauche.
     * @param xb Abscisse de droite.
     * @param color Couleur du remplissage.
     */
    static void fillSpan(Bitmap &bitmap, int row, double xa, double xb, const Color &color);
};

#endif /* RASTERIZER_H */
