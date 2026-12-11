/**
 * @file FilledFont.h
 * @brief Police 2 : contour et interieur des lettres en noir.
 */
#ifndef FILLEDFONT_H
#define FILLEDFONT_H

#include "OutlineFont.h"

/**
 * @brief Police "remplie" : comme OutlineFont, mais l'interieur est aussi noir.
 */
class FilledFont : public OutlineFont
{
public:
    /**
     * @brief Donne le nom de la police.
     * @return Le nom de la police.
     */
    virtual std::string name() const override;

protected:
    /**
     * @brief Remplit l'interieur de la lettre en noir, puis trace son contour.
     * @param bitmap Bitmap blanc a colorier.
     * @param contours Contours de la lettre, en coordonnees de pixels.
     */
    virtual void paint(Bitmap &bitmap, const Polygons &contours) const override;
};

#endif /* FILLEDFONT_H */
