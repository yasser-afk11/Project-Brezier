/**
 * @file Bitmap.h
 * @brief Bitmap : un rectangle de pixels colores.
 */
#ifndef BITMAP_H
#define BITMAP_H

#include <vector>

#include "Color.h"

/**
 * @brief Un rectangle de pixels. Le pixel (0, 0) est en haut a gauche.
 *
 * Les pixels sont stockes sous la forme R, G, B, A (4 octets chacun, A vaut
 * toujours 255), ce qui est directement le format attendu par SDL.
 */
class Bitmap
{
public:
    /**
     * @brief Cree un bitmap uni.
     * @param width Largeur en pixels (>= 0).
     * @param height Hauteur en pixels (>= 0).
     * @param background Couleur de remplissage initiale.
     */
    Bitmap(int width, int height, const Color &background = Color::white());

    /**
     * @brief Donne la largeur en pixels.
     * @return La largeur, en pixels.
     */
    int width() const { return width_; }

    /**
     * @brief Donne la hauteur en pixels.
     * @return La hauteur, en pixels.
     */
    int height() const { return height_; }

    /**
     * @brief Indique si un pixel est dans le bitmap.
     * @param x Abscisse du pixel.
     * @param y Ordonnee du pixel.
     * @return true si 0 <= x < largeur et 0 <= y < hauteur.
     */
    bool contains(int x, int y) const;

    /**
     * @brief Colorie un pixel. Ne fait rien si le pixel est hors du bitmap.
     * @param x Abscisse du pixel.
     * @param y Ordonnee du pixel.
     * @param color Nouvelle couleur.
     */
    void set(int x, int y, const Color &color);

    /**
     * @brief Lit la couleur d'un pixel.
     * @param x Abscisse du pixel.
     * @param y Ordonnee du pixel.
     * @return La couleur du pixel, ou du blanc si le pixel est hors du bitmap.
     */
    Color get(int x, int y) const;

    /**
     * @brief Remplit tout le bitmap avec une couleur.
     * @param color La couleur.
     */
    void fill(const Color &color);

    /**
     * @brief Recopie un autre bitmap dans celui-ci (les pixels hors limites sont ignores).
     * @param source Bitmap a recopier.
     * @param x Abscisse ou placer le coin haut-gauche de source.
     * @param y Ordonnee ou placer le coin haut-gauche de source.
     */
    void blit(const Bitmap &source, int x, int y);

    /**
     * @brief Donne les octets RGBA de tous les pixels, ligne par ligne.
     * @return Un pointeur vers le premier octet (ou 0 si le bitmap est vide).
     */
    const unsigned char *data() const { return pixels_.empty() ? 0 : &pixels_[0]; }

    /**
     * @brief Donne le nombre d'octets d'une ligne de pixels.
     * @return La largeur d'une ligne, en octets.
     */
    int pitch() const { return width_ * 4; }

private:
    int width_;                         /**< Largeur en pixels. */
    int height_;                        /**< Hauteur en pixels. */
    std::vector<unsigned char> pixels_; /**< Octets RGBA. */
};

#endif /* BITMAP_H */
