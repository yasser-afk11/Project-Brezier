/**
 * @file Rasterizer.cpp
 * @brief Implementation de la classe Rasterizer.
 */
#include "Rasterizer.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
/**
 * @brief Donne le pixel qui contient une coordonnee reelle.
 * @param value Coordonnee reelle.
 * @return Le numero de pixel correspondant.
 */
int pixelOf(double value)
{
    return static_cast<int>(std::floor(value));
}
} // namespace

void Rasterizer::drawLine(Bitmap &bitmap, int x0, int y0, int x1, int y1, const Color &color)
{
    int dx = std::abs(x1 - x0);
    int dy = -std::abs(y1 - y0);
    int stepX = (x0 < x1) ? 1 : -1;
    int stepY = (y0 < y1) ? 1 : -1;
    int error = dx + dy;
    while (true)
    {
        bitmap.set(x0, y0, color);
        if (x0 == x1 && y0 == y1)
        {
            break;
        }
        int doubled = 2 * error;
        if (doubled >= dy)
        {
            error += dy;
            x0 += stepX;
        }
        if (doubled <= dx)
        {
            error += dx;
            y0 += stepY;
        }
    }
}

void Rasterizer::drawPolygons(Bitmap &bitmap, const Polygons &polygons, const Color &color)
{
    for (size_t i = 0; i < polygons.size(); ++i)
    {
        const Polygon &polygon = polygons[i];
        for (size_t j = 0; j < polygon.size(); ++j)
        {
            const Point &a = polygon[j];
            const Point &b = polygon[(j + 1) % polygon.size()];
            drawLine(bitmap, pixelOf(a.x), pixelOf(a.y), pixelOf(b.x), pixelOf(b.y), color);
        }
    }
}

std::vector<double> Rasterizer::crossings(const Polygons &polygons, double y)
{
    std::vector<double> xs;
    for (size_t i = 0; i < polygons.size(); ++i)
    {
        const Polygon &polygon = polygons[i];
        for (size_t j = 0; j < polygon.size(); ++j)
        {
            const Point &a = polygon[j];
            const Point &b = polygon[(j + 1) % polygon.size()];
            double top = std::min(a.y, b.y);
            double bottom = std::max(a.y, b.y);
            if (top <= y && y < bottom)
            {
                xs.push_back(a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y));
            }
        }
    }
    std::sort(xs.begin(), xs.end());
    return xs;
}

void Rasterizer::fillSpan(Bitmap &bitmap, int row, double xa, double xb, const Color &color)
{
    /* Le pixel i est dedans si xa <= i + 0.5 < xb. */
    int first = static_cast<int>(std::ceil(xa - 0.5));
    int last = static_cast<int>(std::ceil(xb - 0.5)) - 1;
    for (int x = first; x <= last; ++x)
    {
        bitmap.set(x, row, color);
    }
}

void Rasterizer::fillPolygons(Bitmap &bitmap, const Polygons &polygons, const Color &color)
{
    for (int row = 0; row < bitmap.height(); ++row)
    {
        std::vector<double> xs = crossings(polygons, row + 0.5);
        for (size_t i = 0; i + 1 < xs.size(); i += 2)
        {
            fillSpan(bitmap, row, xs[i], xs[i + 1], color);
        }
    }
}

void Rasterizer::addBorder(Bitmap &bitmap, const Color &inside, const Color &border, int thickness)
{
    const Bitmap original = bitmap;
    for (int y = 0; y < original.height(); ++y)
    {
        for (int x = 0; x < original.width(); ++x)
        {
            if (!(original.get(x, y) == inside))
            {
                continue;
            }
            for (int dy = -thickness; dy <= thickness; ++dy)
            {
                for (int dx = -thickness; dx <= thickness; ++dx)
                {
                    if (dx * dx + dy * dy <= thickness * thickness && !(original.get(x + dx, y + dy) == inside))
                    {
                        bitmap.set(x + dx, y + dy, border);
                    }
                }
            }
        }
    }
}
