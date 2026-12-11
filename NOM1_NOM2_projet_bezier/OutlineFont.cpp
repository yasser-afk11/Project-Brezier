/**
 * @file OutlineFont.cpp
 * @brief Implementation de la classe OutlineFont.
 */
#include "OutlineFont.h"

#include "Rasterizer.h"

std::string OutlineFont::name() const
{
    return "Police 1 - contour noir";
}

void OutlineFont::paint(Bitmap &bitmap, const Polygons &contours) const
{
    Rasterizer::drawPolygons(bitmap, contours, Color::black());
}
