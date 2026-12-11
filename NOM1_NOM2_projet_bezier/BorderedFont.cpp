/**
 * @file BorderedFont.cpp
 * @brief Implementation de la classe BorderedFont.
 */
#include "BorderedFont.h"

#include "Rasterizer.h"

std::string BorderedFont::name() const
{
    return "Police 3 - noir rempli, bordure rouge";
}

void BorderedFont::paint(Bitmap &bitmap, const Polygons &contours) const
{
    FilledFont::paint(bitmap, contours);
    Rasterizer::addBorder(bitmap, Color::black(), Color::red(), borderThickness());
}
