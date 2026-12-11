/**
 * @file BorderedFont.h
 * @brief Police 3 : lettres noires entourees d'un contour rouge de deux pixels.
 */
#ifndef BORDEREDFONT_H
#define BORDEREDFONT_H

#include "FilledFont.h"

/**
 * @brief Police "sous-titre" : lettres noires remplies avec une bordure rouge exterieure.
 *
 * Ce style est utile pour les sous-titres de films : le texte reste lisible
 * quelle que soit la couleur de l'image derriere.
 */
class BorderedFont : public FilledFont
{
public:
    /**
     * @brief Donne le nom de la police.
     * @return Le nom de la police.
     */
    virtual std::string name() const override;

    /**
     * @brief Epaisseur de la bordure rouge, en pixels.
     * @return L'epaisseur de la bordure (2).
     */
    static int borderThickness() { return 2; }

protected:
    /**
     * @brief Dessine la lettre remplie, puis ajoute la bordure rouge a l'exterieur.
     * @param bitmap Bitmap blanc a colorier.
     * @param contours Contours de la lettre, en coordonnees de pixels.
     */
    virtual void paint(Bitmap &bitmap, const Polygons &contours) const override;
};

#endif /* BORDEREDFONT_H */
