/**
 * @file FilledFont.cpp
 * @brief Implementation de la classe FilledFont.
 */
#include "FilledFont.h"

#include "Rasterizer.h"

std::string FilledFont::name() const
{
    return "Police 2 - noir rempli";
}

void FilledFont::paint(Bitmap &bitmap, const Polygons &contours) const
{
    Rasterizer::fillPolygons(bitmap, contours, Color::black());
    OutlineFont::paint(bitmap, contours);
}
