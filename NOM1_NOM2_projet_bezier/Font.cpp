/**
 * @file Font.cpp
 * @brief Implementation de la classe Font.
 */
#include "Font.h"

#include <cmath>
#include <stdexcept>

#include "Alphabet.h"

namespace
{
/** @brief Finesse du trace des courbes, en pixels. */
const double kEpsilon = 0.5;
} // namespace

Bitmap Font::render(char c, int height) const
{
    if (height <= 0)
    {
        throw std::invalid_argument("la hauteur d'une lettre doit etre strictement positive");
    }
    const Glyph &glyph = Alphabet::glyph(c);
    const double scale = static_cast<double>(height) / Alphabet::capHeight();
    const int width = static_cast<int>(std::ceil(glyph.width() * scale)) + 2 * margin();
    const int total = static_cast<int>(std::ceil(Alphabet::boxHeight() * scale)) + 2 * margin();
    Polygons contours = glyph.flatten(scale, margin(), margin(), kEpsilon);
    Bitmap bitmap(width, total);
    paint(bitmap, contours);
    return bitmap;
}
