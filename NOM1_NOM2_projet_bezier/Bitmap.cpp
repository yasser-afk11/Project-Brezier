/**
 * @file Bitmap.cpp
 * @brief Implementation de la classe Bitmap.
 */
#include "Bitmap.h"

Bitmap::Bitmap(int width, int height, const Color &background)
    : width_(width < 0 ? 0 : width), height_(height < 0 ? 0 : height),
    pixels_(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4)
{
    fill(background);
}

bool Bitmap::contains(int x, int y) const
{
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

void Bitmap::set(int x, int y, const Color &color)
{
    if (!contains(x, y))
    {
        return;
    }
    size_t index = (static_cast<size_t>(y) * static_cast<size_t>(width_) + static_cast<size_t>(x)) * 4;
    pixels_[index] = color.r;
    pixels_[index + 1] = color.g;
    pixels_[index + 2] = color.b;
    pixels_[index + 3] = 255;
}

Color Bitmap::get(int x, int y) const
{
    if (!contains(x, y))
    {
        return Color::white();
    }
    size_t index = (static_cast<size_t>(y) * static_cast<size_t>(width_) + static_cast<size_t>(x)) * 4;
    return Color(pixels_[index], pixels_[index + 1], pixels_[index + 2]);
}

void Bitmap::fill(const Color &color)
{
    for (int y = 0; y < height_; ++y)
    {
        for (int x = 0; x < width_; ++x)
        {
            set(x, y, color);
        }
    }
}

void Bitmap::blit(const Bitmap &source, int x, int y)
{
    for (int sy = 0; sy < source.height(); ++sy)
    {
        for (int sx = 0; sx < source.width(); ++sx)
        {
            set(x + sx, y + sy, source.get(sx, sy));
        }
    }
}
