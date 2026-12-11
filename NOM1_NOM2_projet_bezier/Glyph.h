/**
 * @file Glyph.h
 * @brief Glyphe : le contour d'un caractere, fait de courbes de Bezier.
 */
#ifndef GLYPH_H
#define GLYPH_H

#include <string>
#include <vector>

#include "Bezier.h"
#include "Point.h"

/**
 * @brief Le dessin (contour) d'un caractere.
 *
 * Un glyphe est un ensemble de contours fermes. Chaque contour est une suite
 * de courbes de Bezier qui se suivent : la fin de l'une est le debut de la
 * suivante. Une lettre comme "O" a deux contours (l'exterieur et le trou).
 *
 * Les coordonnees sont exprimees dans une grille de dessin abstraite
 * (la hauteur d'une majuscule vaut 100) ; elles sont agrandies au moment
 * de l'affichage, ce qui permet d'avoir toutes les tailles avec un seul dessin.
 */
class Glyph
{
public:
    /** @brief Un contour ferme : une suite de courbes consecutives. */
    typedef std::vector<Bezier> Contour;

    /**
     * @brief Construit un glyphe vide.
     * @param width Largeur du glyphe dans la grille de dessin.
     */
    explicit Glyph(double width = 0.0);

    /**
     * @brief Construit un glyphe a partir d'une description textuelle.
     *
     * La description est une suite de commandes separees par des espaces :
     * - `M x y` : commence un nouveau contour au point (x, y) ;
     * - `L x y` : segment (Bezier lineaire) jusqu'a (x, y) ;
     * - `Q cx cy x y` : Bezier quadratique de point de controle (cx, cy) jusqu'a (x, y) ;
     * - `Z` : ferme le contour en revenant a son point de depart.
     *
     * @param width Largeur du glyphe dans la grille de dessin.
     * @param path Description du contour.
     * @return Le glyphe correspondant.
     * @throw std::invalid_argument si la description est incorrecte.
     */
    static Glyph fromPath(double width, const std::string &path);

    /**
     * @brief Donne la largeur du glyphe (grille de dessin).
     * @return La largeur du glyphe.
     */
    double width() const { return width_; }

    /**
     * @brief Donne les contours du glyphe.
     * @return La liste des contours.
     */
    const std::vector<Contour> &contours() const { return contours_; }

    /**
     * @brief Ajoute un contour ferme au glyphe.
     * @param contour Les courbes du contour, dans l'ordre.
     */
    void addContour(const Contour &contour);

    /**
     * @brief Transforme les courbes en contours de segments (polygones).
     * @param scale Facteur d'agrandissement (pixels par unite de la grille).
     * @param dx Decalage horizontal en pixels.
     * @param dy Decalage vertical en pixels.
     * @param epsilon Finesse du trace, en pixels.
     * @return Un polygone par contour.
     */
    Polygons flatten(double scale, double dx, double dy, double epsilon) const;

private:
    double width_;                  /**< Largeur dans la grille de dessin. */
    std::vector<Contour> contours_; /**< Les contours fermes. */
};

#endif /* GLYPH_H */
