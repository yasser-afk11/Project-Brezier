/**
 * @file AlphabetView.h
 * @brief Une fenetre qui affiche l'alphabet complet dans une police donnee.
 */
#ifndef ALPHABETVIEW_H
#define ALPHABETVIEW_H

#include <memory>
#include <vector>

#include "Bitmap.h"
#include "Font.h"
#include "Sdl.h"

/**
 * @brief Affiche les 26 lettres d'une police dans une fenetre (13 lettres par ligne).
 */
class AlphabetView
{
public:
    /**
     * @brief Dessine les 26 lettres puis cree la fenetre qui les montre.
     * @param font Police a utiliser (son nom devient le titre de la fenetre).
     * @param letterHeight Hauteur d'une majuscule, en pixels.
     * @param x Abscisse de la fenetre sur l'ecran.
     * @param y Ordonnee de la fenetre sur l'ecran.
     * @throw std::runtime_error si la fenetre ne peut pas etre creee.
     */
    AlphabetView(const Font &font, int letterHeight, int x, int y);

    /** @brief Une vue ne se copie pas. */
    AlphabetView(const AlphabetView &) = delete;

    /** @brief Une vue ne se copie pas. */
    AlphabetView &operator=(const AlphabetView &) = delete;

    /**
     * @brief Donne la hauteur de la fenetre, en pixels.
     * @return La hauteur de la fenetre.
     */
    int windowHeight() const { return window_->height(); }

    /** @brief Rafraichit la fenetre a l'ecran. */
    void present() { window_->present(); }

private:
    /**
     * @brief Nombre de lettres par ligne.
     * @return Le nombre de colonnes (13).
     */
    static int columns() { return 13; }

    /**
     * @brief Marge entre le bord de la fenetre et les lettres, en pixels.
     * @return La marge, en pixels.
     */
    static int outerMargin() { return 12; }

    /**
     * @brief Espace entre deux lettres, en pixels.
     * @return L'espace, en pixels.
     */
    static int gap() { return 8; }

    /**
     * @brief Dessine toutes les lettres de l'alphabet.
     * @param font Police a utiliser.
     * @param letterHeight Hauteur d'une majuscule, en pixels.
     * @return Les 26 bitmaps, dans l'ordre alphabetique.
     */
    static std::vector<Bitmap> renderLetters(const Font &font, int letterHeight);

    /**
     * @brief Cherche la largeur du plus large des bitmaps.
     * @param letters Les bitmaps.
     * @return La largeur maximale, en pixels.
     */
    static int widestLetter(const std::vector<Bitmap> &letters);

    /**
     * @brief Place les lettres dans la fenetre, sur une grille.
     * @param letters Les bitmaps des lettres.
     */
    void drawLetters(const std::vector<Bitmap> &letters);

    std::unique_ptr<Sdl> window_; /**< La fenetre. */
};

#endif /* ALPHABETVIEW_H */
