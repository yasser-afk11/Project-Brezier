/**
 * @file Color.h
 * @brief Couleur RGB et couleurs usuelles.
 */
#ifndef COLOR_H
#define COLOR_H

/**
 * @brief Une couleur opaque : trois composantes entre 0 et 255.
 */
struct Color
{
    unsigned char r; /**< Quantite de rouge. */
    unsigned char g; /**< Quantite de vert. */
    unsigned char b; /**< Quantite de bleu. */

    /**
     * @brief Construit une couleur.
     * @param red Quantite de rouge.
     * @param green Quantite de vert.
     * @param blue Quantite de bleu.
     */
    Color(unsigned char red = 0, unsigned char green = 0, unsigned char blue = 0)
        : r(red), g(green), b(blue)
    {
    }

    /**
     * @brief Compare deux couleurs.
     * @param other L'autre couleur.
     * @return true si les trois composantes sont identiques.
     */
    bool operator==(const Color &other) const
    {
        return r == other.r && g == other.g && b == other.b;
    }

    /**
     * @brief Le noir.
     * @return La couleur (0, 0, 0).
     */
    static Color black() { return Color(0, 0, 0); }
    /**
     * @brief Le blanc.
     * @return La couleur (255, 255, 255).
     */
    static Color white() { return Color(255, 255, 255); }
    /**
     * @brief Le rouge.
     * @return La couleur (255, 0, 0).
     */
    static Color red() { return Color(255, 0, 0); }
};

#endif /* COLOR_H */
