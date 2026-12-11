/**
 * @file Glyph.cpp
 * @brief Implementation de la classe Glyph et de la lecture des descriptions de contours.
 */
#include "Glyph.h"

#include <sstream>
#include <stdexcept>

namespace
{
/**
 * @brief Lit les commandes d'une description de contour et fabrique les courbes.
 */
class PathReader
{
public:
    /**
     * @brief Prepare la lecture d'une description.
     * @param path Texte decrivant le contour.
     * @param glyph Glyphe a remplir.
     */
    PathReader(const std::string &path, Glyph &glyph) : in_(path), glyph_(glyph)
    {
        start_.x = start_.y = 0.0;
        current_ = start_;
    }

    /** @brief Lit toute la description et remplit le glyphe. */
    void read()
    {
        char command;
        while (in_ >> command)
        {
            execute(command);
        }
        if (!contour_.empty())
        {
            throw std::invalid_argument("contour non ferme (Z manquant)");
        }
    }

private:
    /**
     * @brief Lit un nombre ; leve une exception s'il manque.
     * @return Le nombre lu.
     */
    double number()
    {
        double value;
        if (!(in_ >> value))
        {
            throw std::invalid_argument("nombre attendu dans la description du glyphe");
        }
        return value;
    }

    /**
     * @brief Lit un point (deux nombres).
     * @return Le point lu.
     */
    Point point()
    {
        Point p;
        p.x = number();
        p.y = number();
        return p;
    }

    /**
     * @brief Execute une commande (M, L, Q ou Z).
     * @param command La lettre de la commande.
     */
    void execute(char command)
    {
        if (command == 'M')
        {
            if (!contour_.empty())
            {
                throw std::invalid_argument("M utilise alors qu'un contour est ouvert");
            }
            start_ = current_ = point();
        }
        else if (command == 'L')
        {
            Point to = point();
            contour_.push_back(Bezier::line(current_, to));
            current_ = to;
        }
        else if (command == 'Q')
        {
            Point control = point();
            Point to = point();
            contour_.push_back(Bezier::quadratic(current_, control, to));
            current_ = to;
        }
        else if (command == 'Z')
        {
            close();
        }
        else
        {
            throw std::invalid_argument("commande inconnue dans la description du glyphe");
        }
    }

    /** @brief Ferme le contour courant et l'ajoute au glyphe. */
    void close()
    {
        if (distance(current_, start_) > 0.0)
        {
            contour_.push_back(Bezier::line(current_, start_));
        }
        if (contour_.empty())
        {
            throw std::invalid_argument("contour vide");
        }
        glyph_.addContour(contour_);
        contour_.clear();
        current_ = start_;
    }

    std::istringstream in_;      /**< Flux de lecture de la description. */
    Glyph &glyph_;               /**< Glyphe en cours de construction. */
    Glyph::Contour contour_;     /**< Courbes du contour en cours. */
    Point start_;                /**< Point de depart du contour en cours. */
    Point current_;              /**< Dernier point atteint. */
};
} // namespace

Glyph::Glyph(double width) : width_(width)
{
}

Glyph Glyph::fromPath(double width, const std::string &path)
{
    Glyph glyph(width);
    PathReader reader(path, glyph);
    reader.read();
    return glyph;
}

void Glyph::addContour(const Contour &contour)
{
    contours_.push_back(contour);
}

Polygons Glyph::flatten(double scale, double dx, double dy, double epsilon) const
{
    Polygons result;
    for (size_t i = 0; i < contours_.size(); ++i)
    {
        const Contour &contour = contours_[i];
        Polygon polygon;
        Point first = contour.front().start();
        first.x = first.x * scale + dx;
        first.y = first.y * scale + dy;
        polygon.push_back(first);
        for (size_t j = 0; j < contour.size(); ++j)
        {
            contour[j].transformed(scale, dx, dy).flatten(polygon, epsilon);
        }
        result.push_back(polygon);
    }
    return result;
}
