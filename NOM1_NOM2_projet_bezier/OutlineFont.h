/**
 * @file OutlineFont.h
 * @brief Police 1 : seul le contour des lettres est trace, en noir.
 */
#ifndef OUTLINEFONT_H
#define OUTLINEFONT_H

#include "Font.h"

/**
 * @brief Police "contour" : les pixels noirs forment uniquement le bord de la lettre.
 */
class OutlineFont : public Font
{
public:
    /**
     * @brief Donne le nom de la police.
     * @return Le nom de la police.
     */
    virtual std::string name() const override;

protected:
    /**
     * @brief Trace le contour de la lettre en noir.
     * @param bitmap Bitmap blanc a colorier.
     * @param contours Contours de la lettre, en coordonnees de pixels.
     */
    virtual void paint(Bitmap &bitmap, const Polygons &contours) const override;
};

#endif /* OUTLINEFONT_H */
