/**
 * @file Bezier.cpp
 * @brief Implementation de la classe Bezier.
 */
#include "Bezier.h"

namespace
{
/** @brief Profondeur maximale de decoupage (securite contre une recursion infinie). */
const int kMaxDepth = 16;

/**
 * @brief Applique agrandissement puis deplacement a un point.
 * @param p Point d'origine.
 * @param scale Facteur d'agrandissement.
 * @param dx Deplacement horizontal.
 * @param dy Deplacement vertical.
 * @return Le point transforme.
 */
Point transformPoint(const Point &p, double scale, double dx, double dy)
{
    Point result;
    result.x = p.x * scale + dx;
    result.y = p.y * scale + dy;
    return result;
}
} // namespace

Bezier::Bezier() : linear_(true)
{
    start_.x = start_.y = 0.0;
    control_ = end_ = start_;
}

Bezier Bezier::line(const Point &from, const Point &to)
{
    Bezier curve;
    curve.start_ = from;
    curve.end_ = to;
    curve.control_ = lerp(from, to, 0.5);
    curve.linear_ = true;
    return curve;
}

Bezier Bezier::quadratic(const Point &from, const Point &control, const Point &to)
{
    Bezier curve;
    curve.start_ = from;
    curve.control_ = control;
    curve.end_ = to;
    curve.linear_ = false;
    return curve;
}

void Bezier::split(double t, Bezier &left, Bezier &right) const
{
    if (linear_)
    {
        Point middle = lerp(start_, end_, t);
        left = Bezier::line(start_, middle);
        right = Bezier::line(middle, end_);
        return;
    }
    /* A1 est sur [P0, C], A2 est sur [C, P1], B est sur [A1, A2]. */
    Point a1 = lerp(start_, control_, t);
    Point a2 = lerp(control_, end_, t);
    Point b = lerp(a1, a2, t);
    left = Bezier::quadratic(start_, a1, b);
    right = Bezier::quadratic(b, a2, end_);
}

bool Bezier::isFlat(double epsilon) const
{
    if (linear_)
    {
        return true;
    }
    return distance(start_, control_) <= epsilon && distance(control_, end_) <= epsilon;
}

void Bezier::flatten(Polygon &out, double epsilon, int depth) const
{
    if (depth >= kMaxDepth || isFlat(epsilon))
    {
        out.push_back(end_);
        return;
    }
    Bezier left;
    Bezier right;
    split(0.5, left, right);
    left.flatten(out, epsilon, depth + 1);
    right.flatten(out, epsilon, depth + 1);
}

Bezier Bezier::transformed(double scale, double dx, double dy) const
{
    Bezier result;
    result.start_ = transformPoint(start_, scale, dx, dy);
    result.control_ = transformPoint(control_, scale, dx, dy);
    result.end_ = transformPoint(end_, scale, dx, dy);
    result.linear_ = linear_;
    return result;
}
